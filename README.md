# Macropad 9 Bluetooth

Firmware ZMK v0.3.0 cho Pro Micro nRF52840 tương thích **nice!nano v2**, encoder EC11 có nút nhấn và 9 LED WS2812B RGB mắc nối tiếp. Đối chiếu sơ đồ chân bo của bạn trước khi hàn. Các số D bên dưới là số chân theo chuẩn Pro Micro. Nếu bo in tên chân Nordic, dùng cột P tương ứng.

## Đấu ma trận

| Hàng | C1 · D8 | C2 · D9 | C3 · D18/A0 |
|---|---|---|---|
| R1 · D4 | K1 | K2 | K3 |
| R2 · D5 | K4 | K5 | K6 |
| R3 · D6 | K7 | K8 | K9 |
| R4 · D7 | Nút E1 | Nút E2 (tùy chọn) | Dự phòng |

Mỗi ô sử dụng một diode 1N4148 riêng. Đấu **cột → switch → anode diode → cathode (đầu có vạch) → hàng**. Hai tiếp điểm của nút nhấn encoder đấu như một switch trong ma trận. Để trống ô chưa lắp. [Cấu hình chiều diode của ZMK](https://zmk.dev/docs/config/kscan)

| Tín hiệu | Chân Pro Micro | Chân nRF52840 |
|---|---|---|
| R1, R2, R3, R4 | D4, D5, D6, D7 | P0.22, P0.24, P1.00, P0.11 |
| C1, C2, C3 | D8, D9, D18/A0 | P1.04, P1.06, P1.15 |
| E1 pha A, B | D2, D3 | P0.17, P0.20 |
| E2 pha A, B | D14, D15 | P1.11, P1.13 |
| Dữ liệu LED | D1/TX | P0.06 |

Nối chân chung C của phần xoay mỗi EC11 xuống GND. Hai đầu A/B dùng điện trở kéo lên nội. Nếu chiều xoay bị ngược, đổi A và B. Mặc định giả định 20 khấc/vòng, 80 chuyển mức/vòng. Chỉnh `steps` và `triggers-per-rotation` trong `matrix.dtsi` nếu encoder có thông số khác. [Pinout nice!nano](https://nicekeyboards.com/docs/nice-nano/pinout-schematic/) · [Encoder ZMK](https://zmk.dev/docs/hardware-integration/encoders)

## LED từng phím

Đấu D1 vào DIN của K1, rồi nối DOUT của mỗi LED vào DIN của LED kế tiếp theo thứ tự K1 → K2 → … → K9, kể cả đoạn K3 → K4. Mỗi LED nhận nguồn và GND song song, có chung GND với bo. Chọn nguồn theo điện áp và dòng định mức của LED. Nếu dùng dải 5 V, dùng bộ chuyển mức logic 3,3 V sang 5 V phù hợp với WS2812B trên đường DIN. Để dùng RGB khi kết nối BLE chạy pin, đường nguồn LED phải hoạt động cả khi rút USB.

Giữ phím nào, LED dưới phím đó sáng màu riêng. Nhả phím thì LED đó tắt. Có thể nhấn đồng thời nhiều phím. Chỉnh chín màu ở bảng `colors` trong `src/per_key.c`, theo thứ tự K1–K9. [Giao tiếp LED trên nRF52](https://zmk.dev/docs/hardware-integration/lighting/underglow)

## Build và nạp

1. Giải nén, đưa toàn bộ nội dung vào thư mục gốc của một repo GitHub của bạn, gồm cả `.github/workflows/build.yml`. Bật GitHub Actions cho repo.
2. Push hoặc vào **Actions → Build Macropad 9 → Run workflow**. Khi build thành công, tải artifact **firmware** và giải nén.
3. Chọn **macropad9-1-encoder.uf2** hoặc **macropad9-2-encoders.uf2** theo số encoder đã lắp.
4. Với bo có bootloader UF2 tương thích nice!nano v2, cắm cáp USB dữ liệu và nhấn reset nhanh hai lần (hoặc chạm RST với GND hai lần). Chép đúng một file UF2 vào ổ bootloader vừa xuất hiện. Bo tự khởi động lại.

## Dùng bàn phím

Mở Bluetooth trên máy tính hoặc điện thoại, ghép đôi **Macropad 9**. Nếu vẫn cắm cáp USB, giữ nút E1 và bấm K4 để chọn đầu ra Bluetooth.

| Điều khiển | Chức năng |
|---|---|
| K1–K9 | Gõ số 1–9 |
| Xoay E1 | Tăng/giảm âm lượng |
| Xoay E2 / nhấn E2 | Page Down hoặc Page Up / bật tắt tiếng |
| Giữ nút E1 + K1, K2 hoặc K3 | Chọn một trong ba hồ sơ Bluetooth |
| Giữ nút E1 + K4 hoặc K5 | Chọn đầu ra Bluetooth hoặc USB |
| Giữ nút E1 + K6, K7 hoặc K8 | Phát/tạm dừng, bài trước hoặc bài sau |
| Giữ nút E1 + K9 | Xóa ghép đôi của hồ sơ đang chọn |

Muốn ghép máy thứ hai, chọn hồ sơ trống bằng E1 + K2 rồi tìm bàn phím trên máy đó. Khi ghép lại hồ sơ đã xóa, xóa mục Macropad 9 cũ trên máy chủ rồi ghép lại. [Bluetooth ZMK](https://zmk.dev/docs/features/bluetooth)

## Mở rộng cùng mạch điều khiển

Hai bản dùng cùng pinout. Bản 1 encoder dùng **10 GPIO** (7 ma trận + 2 pha + 1 RGB). Bản 2 encoder dùng **12 GPIO** (7 + 4 + 1). Phần xoay của E2 được tắt trong bản 1 encoder.

Nếu đang làm PCB, đưa R1–R4, C1–C3, D19/A1, D20/A2, GND, nguồn LED và DOUT của K9 ra pad mở rộng. Để thêm một phím trên bản 2 encoder, dùng ngay R4/C3 và thay binding cuối đang là `&none`. Để thêm bốn vị trí nữa, nối D19 làm C4 và dùng lại R1–R4. Với D20 làm C5, ma trận 4×5 chứa 18 switch và 2 nút encoder.

Trong `boards/shields/macropad9/matrix.dtsi`, thêm GPIO cột, tăng `columns` và bổ sung tọa độ `RC(hàng,cột)` tính từ 0. Thứ tự các tọa độ trong `map` quyết định thứ tự binding ở cả hai lớp trong `bindings.dtsi`. Với bản mở rộng có LED, đặt tọa độ của tất cả switch có LED **ở đầu map theo đúng thứ tự chuỗi LED**, sau đó mới đến nút encoder và ô trống. Cập nhật cả hai lớp theo thứ tự đó, tăng `chain-length` và thêm màu vào `colors`. Build lại sau khi chỉnh.
