#include <zephyr/device.h>
#include <zephyr/drivers/led_strip.h>
#include <zephyr/init.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/atomic.h>
#include <zmk/event_manager.h>
#include <zmk/events/position_state_changed.h>

#define STRIP DT_NODELABEL(pixels)
static const struct device *const strip = DEVICE_DT_GET(STRIP);

/* Index 0 is K1. DIN must follow the same order as the transform's first nine positions. */
static const struct led_rgb colors[] = {
    {.r = 32, .g = 2},  {.r = 32, .g = 10}, {.r = 24, .g = 24},
    {.g = 32, .r = 4},  {.g = 24, .b = 14}, {.g = 18, .b = 28},
    {.b = 32, .r = 2},  {.r = 14, .b = 32}, {.r = 28, .b = 16},
};
BUILD_ASSERT(ARRAY_SIZE(colors) == DT_PROP(STRIP, chain_length));
static ATOMIC_DEFINE(pressed, ARRAY_SIZE(colors));

static void draw(struct k_work *work) {
    struct led_rgb frame[ARRAY_SIZE(colors)] = {0};
    for (size_t i = 0; i < ARRAY_SIZE(colors); ++i) {
        if (atomic_test_bit(pressed, i)) {
            frame[i] = colors[i];
        }
    }
    if (device_is_ready(strip)) {
        led_strip_update_rgb(strip, frame, ARRAY_SIZE(frame));
    }
}
static K_WORK_DEFINE(redraw, draw);

static int on_position(const zmk_event_t *event) {
    const struct zmk_position_state_changed *key = as_zmk_position_state_changed(event);
    if (key && key->position < ARRAY_SIZE(colors)) {
        atomic_set_bit_to(pressed, key->position, key->state);
        k_work_submit(&redraw);
    }
    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(per_key, on_position);
ZMK_SUBSCRIPTION(per_key, zmk_position_state_changed);

static int clear_on_boot(void) {
    k_work_submit(&redraw);
    return 0;
}
SYS_INIT(clear_on_boot, APPLICATION, CONFIG_APPLICATION_INIT_PRIORITY);
