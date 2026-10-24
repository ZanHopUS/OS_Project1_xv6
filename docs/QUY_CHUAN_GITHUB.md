# Quy chuẩn quản lý GitHub và task

**Dự án:** Project 1 — Mở rộng nhân xv6 (RISC-V)
**Repository:** [ZanHopUS/OS_Project1_xv6](https://github.com/ZanHopUS/OS_Project1_xv6)
**Nhánh cơ sở:** `syscall`, đồng bộ từ `upstream/syscall` của MIT

> Bản Markdown này được biên soạn từ [tài liệu PDF gốc](./QUY_CHUAN_GITHUB.pdf) để thuận tiện đọc và review trên GitHub.

## 1. Thành viên và phân công

| Thành viên | Vai trò | Phạm vi |
|---|---|---|
| Trịnh Văn Hợp | Leader / Tech Lead | Quản trị nhánh `syscall`, review mã nguồn, Bài 1 (`xargs`) |
| Vương Đắc Gia Khiêm | Developer | Bài 2 (`tree`) |
| Nguyễn Quang Huy | Developer | Bài 3 (`tracing`) |
| Lê Duy Tài | Developer | Bài 4 (`procinfo`) |

## 2. Chiến lược nhánh

Nhánh `upstream/syscall` là nhánh gốc MIT, chỉ dùng để đồng bộ. Nhánh `syscall` là nhánh chính của nhóm và được bảo vệ; không push trực tiếp lên nhánh này. Phát triển trên nhánh tính năng, sau đó mở pull request để review và merge.

```text
upstream/syscall (MIT, chỉ đọc)
        |
        v
origin/syscall (nhánh chính, bảo vệ)
  ├── feature/xargs             Trịnh Văn Hợp
  ├── feature/tree              Vương Đắc Gia Khiêm
  ├── feature/kernel-tracing    Nguyễn Quang Huy
  └── feature/kernel-procinfo   Lê Duy Tài
```

| Nhánh | Mục đích | Quy tắc |
|---|---|---|
| `syscall` | Nhánh cơ sở chuẩn của dự án | Không push trực tiếp; cập nhật thông qua pull request |
| `feature/xargs` | Tiện ích đọc stdin và gọi `fork`/`exec` | Làm việc độc lập trên `user/xargs.c` |
| `feature/tree` | Tiện ích duyệt cây thư mục | Làm việc độc lập trên `user/tree.c` |
| `feature/kernel-tracing` | Syscall trace, bitmask và log trap | Thay đổi liên quan `kernel/syscall.c`, `sysproc.c`, `proc.c` và `proc.h` |
| `feature/kernel-procinfo` | Syscall truy vấn thông tin tiến trình | Tạo nhánh sau khi tracing được tích hợp để giảm xung đột ở kernel dispatch |
| `fix/*` | Sửa lỗi sau tích hợp | Đặt tên mô tả, ví dụ `fix/tree-recursion-overflow` |
| `docs/*` | Tài liệu và báo cáo | Chứa thay đổi tài liệu trong `docs/` hoặc báo cáo |

### Quy trình làm việc hằng ngày

1. Cập nhật nhánh cơ sở:

   ```sh
   git switch syscall
   git pull origin syscall
   ```

2. Tạo nhánh tính năng từ `syscall`:

   ```sh
   git switch -c feature/<ten-nhanh>
   # Ví dụ: git switch -c feature/tree
   ```

3. Trước khi commit, kiểm tra trạng thái và không đưa file build vào thay đổi:

   ```sh
   make clean
   git status
   git add <cac-file-can-thiet>
   git commit -m "feat: implement tree directory traversal"
   git push -u origin feature/tree
   ```

## 3. Quy chuẩn commit

Dùng tiền tố theo Conventional Commits để mô tả loại thay đổi:

| Tiền tố | Mục đích | Ví dụ |
|---|---|---|
| `feat:` | Thêm tính năng | `feat: add argument parsing to xargs` |
| `fix:` | Sửa lỗi | `fix: skip dot directories in tree` |
| `refactor:` | Cải thiện cấu trúc, không đổi hành vi | `refactor: simplify path handling` |
| `test:` | Thêm hoặc cập nhật kiểm thử | `test: add procinfo test cases` |
| `docs:` | Cập nhật tài liệu | `docs: update testing instructions` |

## 4. Pull request và review

1. Khi hoàn tất thay đổi trên nhánh tính năng, push nhánh lên GitHub và tạo pull request vào `syscall`.
2. Mô tả phạm vi thay đổi, ghi rõ lệnh kiểm thử và kết quả thực tế; liên kết issue liên quan nếu có.
3. Tech Lead review mã nguồn và kiểm thử cục bộ.
4. Chỉ merge sau khi thay đổi đạt yêu cầu; dùng **Squash and merge** để giữ lịch sử nhánh chính gọn.

Repository có sẵn [mẫu pull request](../.github/pull_request_template.md).

## 5. Theo dõi task

Nhóm sử dụng GitHub Projects và GitHub Issues:

- **Todo:** nhiệm vụ đã phân rã nhưng chưa bắt đầu.
- **In Progress:** thành viên đang thực hiện; mỗi người chỉ nên phụ trách một task đang làm tại một thời điểm.
- **In Review:** đã mở pull request và đang chờ review.
- **Done:** pull request đã merge vào `syscall`, kiểm thử đạt và bằng chứng nghiệm thu đã được lưu.

Để xem issue được giao cho mình, mở tab **Issues** và dùng bộ lọc:

```text
is:issue is:open assignee:@me
```

Để tự động đóng issue sau khi pull request được merge, thêm từ khóa liên kết vào phần mô tả pull request hoặc commit:

```text
Closes #2
```

Danh sách tiến độ trong repository được duy trì tại [TASKS.md](./TASKS.md).

## 6. An toàn mã nguồn và xử lý xung đột

- Trước khi stage thay đổi, chạy `make clean` và kiểm tra `git status`.
- Không commit file build/phát sinh như `*.o`, `*.d`, `fs.img` hoặc kernel đã biên dịch.
- Nếu `syscall` có cập nhật mới trong khi đang làm nhánh tính năng, đồng bộ như sau:

  ```sh
  git switch syscall
  git pull origin syscall
  git switch feature/<ten-nhanh>
  git merge syscall
  ```

- Nếu có xung đột, giải quyết và kiểm tra các file bị ảnh hưởng (đặc biệt `Makefile` và `kernel/syscall.c`), sau đó stage các file đã sửa và commit:

  ```sh
  git add <cac-file-da-giai-quyet>
  git commit -m "fix: resolve merge conflicts"
  ```
