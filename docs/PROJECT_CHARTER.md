# Điều lệ dự án xv6 RISC-V

## Tổng quan

- **Mục tiêu:** Mở rộng xv6 RISC-V với hai tiện ích user space và hai system call.
- **Nhánh cơ sở:** `syscall`, đồng bộ từ `upstream/syscall` của MIT.
- **Nhóm:** Trịnh Văn Hợp (Lead), Vương Đắc Gia Khiêm, Nguyễn Quang Huy, Lê Duy Tài.
- **Phân công, tiêu chí kỹ thuật và nghiệm thu module:**

| Module | Phụ trách | Phạm vi và yêu cầu chính | Tiêu chí đạt |
|---|---|---|---|
| MOD-01 `xargs` | Trịnh Văn Hợp | `user/xargs.c`: đọc stdin, tách đối số theo dòng, chạy lệnh qua `fork`/`exec`/`wait`. | `sh < xargstest.sh` kết thúc với `$ OK`. |
| MOD-02 `tree` | Vương Đắc Gia Khiêm | `user/tree.c`: duyệt thư mục bằng `dirent`/`fstat`, bỏ qua `.` và `..`, in phân cấp, đếm file và thư mục. | Hiển thị đúng cây thư mục và thống kê. |
| MOD-03 `tracing` | Nguyễn Quang Huy | Syscall `trace` số 22; lưu mask trong `struct proc`, kế thừa khi `fork`, chỉ log syscall được chọn. | Vượt các test trong `user/trace.c`. |
| MOD-04 `procinfo` | Lê Duy Tài | Syscall truy vấn tiến trình; khóa bảng `proc`, sao chép dữ liệu user an toàn bằng `copyout`. | Trả `0` khi PID hợp lệ, `-1` khi PID không hợp lệ. |

Mỗi module chiếm 2.5/10 điểm. Chi tiết quy trình làm việc, kiểm thử và bàn giao xem [Quy chuẩn GitHub](./QUY_CHUAN_GITHUB.md), [Kế hoạch kiểm thử](./KE_HOACH_KIEM_THU.md) và [Rủi ro & bàn giao](./RUI_RO_DONG_GOI.md).

## Các mốc công việc

1. Thiết lập nhánh chuẩn và quy trình quản lý task.
2. Phát triển, kiểm thử riêng `xargs` và `tree`.
3. Phát triển `tracing`; tích hợp trước `procinfo` để giảm xung đột kernel.
4. Tích hợp bốn module, chạy `usertests`, hoàn thiện báo cáo và đóng gói.

Theo dõi trạng thái từng việc tại [TASKS.md](./TASKS.md).

## Definition of Done

Một thay đổi chỉ được xem là hoàn tất khi:

- `make clean && make qemu` build thành công, không có warning.
- Test của module đạt; không treo, crash hoặc lặp vô hạn.
- `usertests` hoàn tất với `ALL TESTS PASSED`, không Kernel Panic.
- Pull request đã được review và chấp thuận trước khi merge vào `syscall`.
