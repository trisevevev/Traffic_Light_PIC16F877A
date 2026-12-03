# Hệ thống Điều khiển Đèn Giao thông Ngã tư - PIC16F877A

Dự án thiết kế phần cứng và lập trình nhúng điều khiển hệ thống đèn giao thông 4 hướng (12 LED đơn) tích hợp nút nhấn điều khiển chế độ khẩn cấp và chuyển pha thủ công.

## Cấu trúc thư mục dự án
* `Firmware/`: Mã nguồn ngôn ngữ C (`.c`) và file biên dịch nạp chip (`.hex`).
* `Hardware_Altium/`: File thiết kế sơ đồ nguyên lý (`Sheet1.SchDoc`) và mạch in PCB (`PCB1.PcbDoc`) trên Altium Designer.
* `Simulation/`: File chạy mô phỏng kiểm thử trên Proteus (`.pdsprj`).

## Tính năng chính
* **Chế độ tự động (Auto):** Điều khiển tuần tự các pha Xanh - Vàng - Đỏ cho 2 trục đường giao nhau.
* **Chế độ dừng khẩn cấp (STOP ALL - chân RD6):** Chuyển toàn bộ các hướng sang trạng thái đèn Đỏ.
* **Chế độ điều khiển thủ công (MANUAL - chân RD7):** Cho phép chuyển pha đèn trực tiếp bằng nút nhấn.
