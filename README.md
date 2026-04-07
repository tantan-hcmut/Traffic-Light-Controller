# Bộ điều khiển đèn giao thông trên STM32

Dự án hệ thống nhúng điều khiển đèn giao thông sử dụng **STM32F103RB**, thư viện **STM32 HAL**, **cooperative scheduler** và **finite state machine (FSM)**. Hệ thống điều khiển 2 cụm đèn giao thông, quét 4 nút nhấn có chống rung bằng phần mềm, đồng thời hiển thị trạng thái và thời gian đếm ngược trên **LCD 16x2 giao tiếp I2C**.


## Điểm nổi bật

- Sử dụng **STM32F103RB + STM32 HAL**
- Thiết kế **hướng sự kiện** với **cooperative scheduler**
- Dùng **FSM** để quản lý pha đèn và các chế độ cấu hình
- Hỗ trợ **4 nút nhấn** với **debounce bằng phần mềm**
- Hiển thị bằng **LCD 16x2 qua I2C**
- Có **timer interrupt mỗi 10 ms** làm time base cho toàn hệ thống
- Cho phép cấu hình thời gian **Đỏ / Vàng / Xanh** với điều kiện cân bằng:
  - `Đỏ = Vàng + Xanh`

## Chức năng chính

Hệ thống điều khiển **2 cụm đèn giao thông**:

- **Cụm đèn 1**: Đỏ / Vàng / Xanh
- **Cụm đèn 2**: Đỏ / Vàng / Xanh

### Chế độ hoạt động bình thường
Bộ điều khiển chạy theo 4 pha:

1. **Cụm 1 Xanh** - **Cụm 2 Đỏ**
2. **Cụm 1 Vàng** - **Cụm 2 Đỏ**
3. **Cụm 1 Đỏ** - **Cụm 2 Xanh**
4. **Cụm 1 Đỏ** - **Cụm 2 Vàng**

LCD hiển thị đếm ngược tương ứng với trạng thái hiện tại của 2 cụm đèn.

### Chế độ cấu hình
Người dùng có thể điều chỉnh thời gian bằng 4 nút nhấn:

- **MODE**: chuyển qua các trạng thái cấu hình
- **INC**: tăng giá trị đang chọn
- **DEC**: giảm giá trị đang chọn
- **SAVE**: lưu giá trị vào cấu hình đang chạy

Trước khi quay lại chế độ hoạt động bình thường, hệ thống kiểm tra điều kiện:

```text
Đỏ = Vàng + Xanh
```

Nếu không thỏa điều kiện này, hệ thống sẽ vào trạng thái lỗi/cấu hình để người dùng chỉnh lại.

## Kiến trúc hệ thống

Dự án được chia module rõ ràng để tách phần logic điều khiển và phần giao tiếp phần cứng.

### Các module chính

- **`main.c`**
  - Khởi tạo ngoại vi và các module
  - Thêm task vào scheduler
  - Chạy vòng lặp chính

- **`sched.c` / `sched.h`**
  - Cài đặt **delta-delay cooperative scheduler** bằng linked list
  - Phân phối task định kỳ trong vòng lặp chính

- **`fsm.c` / `fsm.h`**
  - Chứa logic nghiệp vụ của hệ thống
  - Quản lý pha đèn, trạng thái cấu hình và trạng thái lỗi

- **`button.c` / `button.h`**
  - Đọc tín hiệu từ nút nhấn
  - Chống rung nút bằng phần mềm
  - Có hỗ trợ long-press ở mức code

- **`light.c` / `light.h`**
  - Điều khiển 2 cụm LED đèn giao thông
  - Hỗ trợ bật/tắt/chớp LED

- **`timer.c` / `timer.h`**
  - Cung cấp time base cho hệ thống
  - Gọi logic quét nút và cập nhật scheduler mỗi 10 ms

- **`i2c-lcd.c` / `i2c-lcd.h`**
  - Điều khiển LCD qua I2C
  - Hiển thị màn hình khởi động, đếm ngược và cấu hình

- **`global.c` / `global.h`**
  - Lưu trạng thái hệ thống, pha đèn và các tham số thời gian

## Máy trạng thái hữu hạn (FSM)

### Các trạng thái chính

- `STATE_INIT`
- `STATE_AUTO_NORM`
- `STATE_AUTO_RED`
- `STATE_AUTO_YEL`
- `STATE_AUTO_GRN`
- `STATE_AUTO_ERROR`

### Các pha đèn

- `PHASE_1_GREEN_2_RED`
- `PHASE_1_YELLOW_2_RED`
- `PHASE_1_RED_2_GREEN`
- `PHASE_1_RED_2_YELLOW`

## Các tác vụ trong scheduler

Sau khi khởi tạo, hệ thống đăng ký các task định kỳ như sau:

| Task | Hàm | Chu kỳ | Mục đích |
|---|---|---:|---|
| FSM run | `fsm_run` | 1000 ms | Điều phối logic chính |
| Button scan logic | `fsm_button_scan` | 10 ms | Xử lý sự kiện từ nút nhấn |
| Countdown update | `fsm_countdown_update` | 1000 ms | Cập nhật bộ đếm đèn |
| LCD update | `fsm_lcd_update` | 100 ms | Cập nhật nội dung LCD |
| Flash / blink update | `fsm_flash_update` | 500 ms | Làm nhấp nháy LED ở mode config/error |

Scheduler được cập nhật bởi **timer interrupt 10 ms**.

## Phần cứng sử dụng

### Vi điều khiển
- **STM32F103RB**

### Ngõ vào
- 4 nút nhấn:
  - `Button 1` -> DEC
  - `Button 2` -> INC
  - `Button 3` -> MODE
  - `Button 4` -> SAVE

### Ngõ ra
- 6 LED:
  - Cụm 1: Đỏ / Vàng / Xanh
  - Cụm 2: Đỏ / Vàng / Xanh
- LCD 16x2 dùng I2C

## Sơ đồ chân

### Nút nhấn

| Chức năng | Chân |
|---|---|
| Button 1 / DEC | `PA0` |
| Button 2 / INC | `PA1` |
| Button 3 / MODE | `PA4` |
| Button 4 / SAVE | `PB0` |

### LED đèn giao thông

| Tín hiệu | Chân |
|---|---|
| LED Đỏ 1 | `PA2` |
| LED Vàng 1 | `PA3` |
| LED Xanh 1 | `PA10` |
| LED Đỏ 2 | `PB3` |
| LED Vàng 2 | `PB4` |
| LED Xanh 2 | `PB5` |

### LCD / giao tiếp

- LCD dùng **I2C1**.

> Tùy theo board và cấu hình trong file `.ioc`, nên kiểm tra lại chân I2C trước khi nạp xuống phần cứng.

## Cấu hình thời gian mặc định

Được khai báo trong `Core/Src/global.c`:

- `Đỏ = 5 s`
- `Vàng = 2 s`
- `Xanh = 3 s`

Các giá trị này thỏa điều kiện:

```text
5 = 2 + 3
```

## Cấu trúc thư mục

```text
.
├── Core
│   ├── Inc
│   │   ├── button.h
│   │   ├── fsm.h
│   │   ├── global.h
│   │   ├── i2c-lcd.h
│   │   ├── light.h
│   │   ├── sched.h
│   │   ├── timer.h
│   │   └── main.h
│   └── Src
│       ├── button.c
│       ├── fsm.c
│       ├── global.c
│       ├── i2c-lcd.c
│       ├── light.c
│       ├── main.c
│       ├── sched.c
│       └── timer.c
├── Drivers
├── projectvxl.ioc
├── STM32F103RBTX_FLASH.ld
```

## Luồng hoạt động

1. Khởi tạo ngoại vi của vi điều khiển.
2. Khởi tạo global state, timer, button, light, scheduler, FSM và LCD.
3. Đăng ký các task định kỳ vào scheduler.
4. `TIM2` tạo time base 10 ms.
5. Scheduler dispatch task trong vòng lặp `while(1)`.
6. FSM điều khiển logic pha đèn và quy trình cấu hình.

## Cách build và chạy

### Cách 1: STM32CubeIDE
1. Mở project bằng **STM32CubeIDE**.
2. Kiểm tra lại file `.ioc` nếu cần.
3. Build project.
4. Nạp xuống board STM32.
5. Kết nối LED, nút nhấn và LCD theo đúng pin mapping.

### Cách 2: Dùng artifact build có sẵn
Trong thư mục `Debug/` đã có các file như:
- `.elf`
- `.hex`
- `.map`

Có thể dùng lại nếu phù hợp với board và trạng thái source hiện tại.

## Tác giả

- **Trần Phương Trường An**
- **Bùi Đức Duy**
