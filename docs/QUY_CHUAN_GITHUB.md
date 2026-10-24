# Quy chuẩn GitHub và task

**Repository:** [ZanHopUS/OS_Project1_xv6](https://github.com/ZanHopUS/OS_Project1_xv6)
**Nhánh chuẩn:** `syscall`, đồng bộ từ `upstream/syscall` của MIT.

## Nhánh và quy trình

- `upstream/syscall` chỉ dùng để đồng bộ; không phát triển trực tiếp trên nhánh này.
- `syscall` là nhánh chính được bảo vệ; không push trực tiếp.
- Tạo nhánh tính năng từ `syscall`, ví dụ: `feature/xargs`, `feature/tree`, `feature/kernel-tracing`, `feature/kernel-procinfo`.
- Hoàn thành thay đổi thì mở pull request vào `syscall`, ghi phạm vi, lệnh và kết quả test. Chỉ merge sau review; dùng **Squash and merge**.
- Tích hợp `tracing` trước `procinfo` vì hai phần cùng thay đổi kernel dispatch.

```sh
git switch syscall
git pull origin syscall
git switch -c feature/<ten-nhanh>
# Sau khi hoàn tất:
make clean
git status
git add <cac-file-can-thiet>
git commit -m "feat: describe the change"
git push -u origin feature/<ten-nhanh>
```

Nếu nhánh chuẩn cập nhật, pull `syscall` rồi merge vào nhánh tính năng. Kiểm tra kỹ các xung đột trong `Makefile` và `kernel/syscall.c`.

## Commit, review và task

Dùng tiền tố Conventional Commits: `feat:` (tính năng), `fix:` (sửa lỗi), `refactor:` (tái cấu trúc), `test:` (kiểm thử), `docs:` (tài liệu).

Theo dõi task bằng GitHub Projects/Issues: **Todo → In Progress → In Review → Done**. Chỉ chuyển sang Done sau khi PR được merge, test đạt và bằng chứng nghiệm thu được lưu. Có thể liên kết issue trong PR bằng `Closes #<số>`.

## Tránh đưa file build vào Git

Chạy `make clean`, xem `git status` và chỉ stage file cần thiết. Không commit `*.o`, `*.d`, `fs.img` hoặc kernel đã biên dịch.

Xem [mẫu pull request](../.github/pull_request_template.md) và [tiến độ task](./TASKS.md).
