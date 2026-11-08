# Tiến độ đồ án xv6 RISC-V

Trạng thái được cập nhật tại đây; đặc tả nằm trong [Project Charter](./PROJECT_CHARTER.md), test trong [Kế hoạch kiểm thử](./KE_HOACH_KIEM_THU.md).

## User space

- [x] **MOD-01 — `xargs`:** Đọc stdin, tạo tiến trình chạy lệnh và đăng ký trong Makefile. `sh < xargstest.sh` đạt, kết thúc bằng `$ OK`. Phụ trách: Trịnh Văn Hợp.
- [x] **MOD-02 — `tree`:** Duyệt thư mục đệ quy, in phân cấp và thống kê; tránh lặp `.`/`..`. Kiểm thử QEMU cho thư mục lồng nhau, file đơn, thư mục hiện tại và đường dẫn không tồn tại đều đạt. Phụ trách: Vương Đắc Gia Khiêm.

## Kernel space

- [x] **MOD-03 — `tracing`:** Syscall trace, mask theo tiến trình, kế thừa khi fork và log syscall. QEMU xác nhận lọc `read`, trace tất cả syscall và kế thừa khi fork. Phụ trách: Nguyễn Quang Huy.
- [x] **MOD-04 — `procinfo`:** Syscall truy vấn tiến trình, đồng bộ truy cập bảng proc và `copyout` an toàn. QEMU xác nhận PID hiện tại trả thông tin hợp lệ và PID không tồn tại được báo lỗi. Phụ trách: Lê Duy Tài.

