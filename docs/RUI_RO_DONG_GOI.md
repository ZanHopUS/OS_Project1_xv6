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
- [ ] Chạy `make clean`; kiểm tra `git status`, không có file build trong thay đổi.
- [ ] Cập nhật remote `upstream`, rồi xuất patch so với nhánh chuẩn:

  ```sh
  git fetch upstream syscall
  git diff upstream/syscall > submission.patch
  ```

- [ ] Kiểm tra `submission.patch` không chứa dữ liệu nhị phân (`GIT binary patch`).
- [ ] Đóng gói patch, `Makefile`, thư mục `kernel/`, `user/` và `Report.pdf`; đặt tên ZIP theo MSSV của bốn thành viên.
- [ ] Kiểm tra ZIP có đủ nội dung trước khi nộp.

Đảm bảo remote `upstream`, nhánh `syscall`, lệnh `zip` và `Report.pdf` sẵn sàng. Tiêu chí nghiệm thu code xem trong [Project Charter](./PROJECT_CHARTER.md).
