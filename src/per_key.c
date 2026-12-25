#include <errno.h>
#include <zephyr/device.h>
#include <zephyr/drivers/led_strip.h>
#include <zephyr/sys/atomic.h>
#include <zephyr/sys/util.h>
#include <zmk/event_manager.h>
#include <zmk/events/position_state_changed.h>

#define FILTER DT_NODELABEL(key_lights)
#define STRIP DT_PHANDLE(FILTER, strip)
#define PIXEL_COUNT DT_PROP(FILTER, chain_length)
BUILD_ASSERT(PIXEL_COUNT == DT_PROP(STRIP, chain_length));

static const struct device *const strip = DEVICE_DT_GET(STRIP);
static ATOMIC_DEFINE(pressed, PIXEL_COUNT);

/* These tints repeat if the LED chain is extended. They follow DIN order. */
static const struct led_rgb tints[] = {
    {.r = 255, .g = 16},  {.r = 255, .g = 80},  {.r = 192, .g = 192},
    {.g = 255, .r = 32},  {.g = 192, .b = 112}, {.g = 144, .b = 224},
    {.b = 255, .r = 16},  {.r = 112, .b = 255}, {.r = 224, .b = 128},
};

static int update_rgb(const struct device *dev, struct led_rgb *pixels, size_t count) {
    ARG_UNUSED(dev);

    if (!device_is_ready(strip)) {
        return -ENODEV;
    }
    if (count != PIXEL_COUNT) {
        return -EINVAL;
    }

    for (size_t i = 0; i < count; ++i) {
        if (!atomic_test_bit(pressed, i)) {
            continue;
        }

        /* Preserve the effect's peak brightness, including black frames when off. */
        const struct led_rgb *tint = &tints[i % ARRAY_SIZE(tints)];
        unsigned int peak = MAX(MAX(pixels[i].r, pixels[i].g), pixels[i].b);
        pixels[i].r = pixels[i].r / 4 + tint->r * peak * 3 / (255 * 4);
        pixels[i].g = pixels[i].g / 4 + tint->g * peak * 3 / (255 * 4);
        pixels[i].b = pixels[i].b / 4 + tint->b * peak * 3 / (255 * 4);
    }

    return led_strip_update_rgb(strip, pixels, count);
}

static const struct led_strip_driver_api strip_api = {
    .update_rgb = update_rgb,
};

DEVICE_DT_DEFINE(FILTER, NULL, NULL, NULL, NULL, POST_KERNEL,
                 CONFIG_KERNEL_INIT_PRIORITY_DEVICE, &strip_api);

static int on_position(const zmk_event_t *event) {
    const struct zmk_position_state_changed *key = as_zmk_position_state_changed(event);
    if (key && key->position < PIXEL_COUNT) {
        atomic_set_bit_to(pressed, key->position, key->state);
    }
    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(per_key, on_position);
ZMK_SUBSCRIPTION(per_key, zmk_position_state_changed);
