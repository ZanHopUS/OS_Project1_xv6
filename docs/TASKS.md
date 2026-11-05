# Tiến độ đồ án xv6 RISC-V

Trạng thái được cập nhật tại đây; đặc tả nằm trong [Project Charter](./PROJECT_CHARTER.md), test trong [Kế hoạch kiểm thử](./KE_HOACH_KIEM_THU.md).

## User space

- [x] **MOD-01 — `xargs`:** Đọc stdin, tạo tiến trình chạy lệnh và đăng ký trong Makefile; `xargstest.sh` đạt. Phụ trách: Trịnh Văn Hợp.
- [ ] **MOD-02 — `tree`:** Duyệt thư mục đệ quy, in phân cấp và thống kê; tránh lặp `.`/`..`. Phụ trách: Vương Đắc Gia Khiêm.

## Kernel space

- [ ] **MOD-03 — `tracing`:** Syscall trace, mask theo tiến trình, kế thừa khi fork và log syscall. Phụ trách: Nguyễn Quang Huy.
- [ ] **MOD-04 — `procinfo`:** Syscall truy vấn tiến trình, đồng bộ truy cập bảng proc và `copyout` an toàn. Phụ trách: Lê Duy Tài.

## Tích hợp và bàn giao

- [ ] Tích hợp tracing trước procinfo; hoàn tất review và merge các module.
- [ ] Build sạch, test module và `usertests` đạt.
- [ ] Hoàn tất báo cáo, xuất `submission.patch` và gói bài nộp theo [quy trình bàn giao](./RUI_RO_DONG_GOI.md).
