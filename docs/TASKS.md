# Tiến Độ Đồ Án Hệ Điều Hành (xv6 RISC-V)

> Tài liệu dự án: [Project Charter](./PROJECT_CHARTER.md) | [Quy chuẩn GitHub](./QUY_CHUAN_GITHUB.md) | [Quản trị rủi ro & đóng gói](./RUI_RO_DONG_GOI.md) | [Kế hoạch kiểm thử](./KE_HOACH_KIEM_THU.md) | [Quy chuẩn GitHub (PDF)](./QUY_CHUAN_GITHUB.pdf).

## 1. User Space Utilities
- [ ] **MOD-01 (xargs):** Đọc stdin qua pipe, gom đối số, fork/exec/wait (Phụ trách: Trịnh Văn Hợp)
- [ ] **MOD-02 (tree):** Duyệt thư mục đệ quy, fstat(), định dạng thụt lề, chống lặp `.` và `..` (Phụ trách: Vương Đắc Gia Khiêm)

## 2. Kernel Space System Calls
- [ ] **MOD-03 (tracing):** Syscall 22, trace_mask trong struct proc, kế thừa fork(), log trap syscall() (Phụ trách: Nguyễn Quang Huy)
- [ ] **MOD-04 (procinfo):** Khai báo struct procinfo, lock proc[], quét tiến trình, copyout() (Phụ trách: Lê Duy Tài)

## 3. Tích Hợp & Bàn Giao
- [ ] Chạy kiểm thử toàn diện `usertests` đạt ALL TESTS PASSED
- [ ] Báo cáo kỹ thuật PDF hoàn tất
- [ ] Xuất `submission.patch` và đóng gói zip 4 MSSV
