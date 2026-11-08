# Rủi ro và bàn giao

## Rủi ro cần kiểm soát

| Rủi ro | Kiểm soát |
|---|---|
| Xung đột kernel ở `syscall.c`, `sysproc.c`, `proc.h` | Merge tracing trước; cập nhật nhánh chuẩn rồi mới tích hợp procinfo. |
| Kernel Panic do truy cập con trỏ user | Không giải tham chiếu trực tiếp; dùng `copyin`/`copyout` và kiểm tra kết quả. |
| Tràn stack khi duyệt cây | Giới hạn độ sâu (tối đa 30), tránh mảng cục bộ lớn trong hàm đệ quy. |
| Patch chứa file nhị phân | Chạy `make clean`, kiểm tra patch trước khi đóng gói; từ chối patch có `GIT binary patch`. |

## Checklist đóng gói

- [ ] Tích hợp trên nhánh `syscall`, đã hoàn tất review và kiểm thử theo [kế hoạch test](./KE_HOACH_KIEM_THU.md).
- [x] Chạy `make clean`; kiểm tra `git status`, không có file build trong thay đổi.
- [ ] Cập nhật remote `upstream`, rồi xuất patch so với nhánh chuẩn:

  ```sh
  git fetch upstream syscall
  git diff upstream/syscall > submission.patch
  ```

- [ ] Kiểm tra `submission.patch` không chứa dữ liệu nhị phân (`GIT binary patch`).
- [ ] Đóng gói patch, `Makefile`, thư mục `kernel/`, `user/` và `Report.pdf`; đặt tên ZIP theo MSSV của bốn thành viên.
- [ ] Kiểm tra ZIP có đủ nội dung trước khi nộp.

## Kết quả kiểm tra hiện tại

Đối tượng kiểm tra là nhánh `syscall` tại [commit 753e1fb](https://github.com/ZanHopUS/OS_Project1_xv6/commit/753e1fbcd481a2ea8f1bd919a2f68b4dd03b6775).

| Tiêu chí nghiệm thu | Trạng thái | Bằng chứng / phần còn thiếu |
|---|---|---|
| CI | Đạt có giới hạn | [Run 42500696547](https://github.com/ZanHopUS/OS_Project1_xv6/actions/runs/42500696547) chỉ chạy build kernel/filesystem; không chạy QEMU hoặc grader. |
| Build sạch | Đạt có cảnh báo | `make clean && make kernel/kernel fs.img` thành công; linker cảnh báo các segment RWX của `kernel/kernel`, `user/initcode.out` và `user/_forktest`. Charter yêu cầu build không cảnh báo. |
| `xargs` | Đạt | QEMU: `echo hello too \| xargs echo bye` in `bye hello too`; `sh < xargstest.sh` kết thúc bằng `$ OK`. |
| `tree` | Đạt trên worktree hiện tại | QEMU: cây sâu 30 được duyệt đủ (31 thư mục tính cả gốc); cây sâu hơn 30 báo lỗi. Cây lồng nhau, file đơn, thống kê và đường dẫn sai cũng đạt. Duyệt dùng mảng trạng thái có kích thước giới hạn, đóng/mở lại thư mục cha để tránh tràn stack và cạn file descriptor. |
| `tracing` | Đạt | `python3 grade-lab-syscall trace`: cả 6 bài đều `OK`. |
| `procinfo` | Đạt | QEMU: PID hiện tại trả PID/PPID/state/size/name; PID `9999` được báo không tồn tại. |
| `usertests` | Đạt | Chạy toàn bộ trong QEMU trên checkout hiện tại; kết thúc `ALL TESTS PASSED`. |
| Grader đầy đủ | Chưa đạt | `python3 grade-lab-syscall attack` thất bại: `FAIL: no/incorrect secret`; `user/attack.c` còn TODO. Không triển khai mã rò rỉ bộ nhớ trong đợt nghiệm thu này. |
| Review PR | Chưa xác minh đạt | PR #34–#37 đã merge vào `syscall`, nhưng GitHub không trả review record nào cho các PR này; không có bằng chứng review chấp thuận theo tiêu chí dự án. |
| Đóng gói | Chưa làm | Chưa xuất/kiểm tra `submission.patch`, chưa tạo ZIP; `Report.pdf` không có trong repository. |

`make clean` đã chạy trước các kiểm thử QEMU. Thay đổi MOD-02 trên worktree hiện tại đã vượt kiểm thử giới hạn độ sâu 30 và hồi quy chức năng. Toàn bộ nhánh vẫn chưa thể nghiệm thu: còn chặn bởi test `attack`, cảnh báo linker và thiếu bằng chứng review. Bài `attack` đòi hỏi rò rỉ nội dung bộ nhớ đã giải phóng, trái với việc zero hóa trang để ngăn rò rỉ; cần thống nhất mục tiêu với người phụ trách môn học thay vì đánh dấu đạt một trong hai mục tiêu trái ngược nhau.

Đảm bảo remote `upstream`, nhánh `syscall`, lệnh `zip` và `Report.pdf` sẵn sàng. Tiêu chí nghiệm thu code xem trong [Project Charter](./PROJECT_CHARTER.md).
