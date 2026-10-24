# Kế hoạch kiểm thử và ma trận test case

**Mã tài liệu:** DOC-04
**Dự án:** Đồ án Hệ điều hành — Mở rộng nhân xv6 (RISC-V)

## 1. Ma trận kiểm thử bốn module

| Module | Mã test | Lệnh / dữ liệu đầu vào | Kết quả nghiệm thu |
|---|---|---|---|
| MOD-01 (`xargs`) | TC-X1: Đơn luồng cơ bản | `echo hello too \| xargs echo bye` | In đúng `bye hello too`. |
| MOD-01 (`xargs`) | TC-X2: Tự động hóa tích hợp | `sh < xargstest.sh` | Chạy hết kịch bản; dòng cuối in `$ OK`. |
| MOD-02 (`tree`) | TC-T1: Cây thư mục hiện tại | `tree .` | Hiển thị cây có thụt lề phân cấp và đếm đúng file, thư mục. |
| MOD-02 (`tree`) | TC-T2: Xử lý file đơn | `tree README` | Xử lý lỗi an toàn hoặc in thông tin đường dẫn. |
| MOD-03 (`tracing`) | TC-TR1: Trace đọc file | `trace 32 grep hello README` | Chỉ trace syscall `read` (`32 = 2^5`). |
| MOD-03 (`tracing`) | TC-TR2: Kế thừa tiến trình con | `trace 2147483647 grep hello README` | Trace các syscall phát sinh từ tiến trình cha và con. |
| MOD-04 (`procinfo`) | TC-P1: PID hợp lệ | `test_procinfo <pid>` | In đúng `pid`, `ppid`, `state` và dung lượng bộ nhớ `sz`. |
| MOD-04 (`procinfo`) | TC-P2: PID không tồn tại | `test_procinfo 9999` | Trả về `-1` an toàn, kernel không bị treo. |

## 2. Kiểm thử chịu tải toàn hệ thống

Trước khi bàn giao, cả nhóm chạy `usertests` trong xv6:

1. Khởi động hệ điều hành bằng `make clean && make qemu`.
2. Tại shell xv6, chạy `usertests`.
3. Kết quả đạt yêu cầu là toàn bộ bài kiểm thử, bao gồm các bài liên quan đến `fork`, `pipe`, `sbrk`, bộ nhớ và filesystem, hoàn tất và in `ALL TESTS PASSED`.
4. Nếu xảy ra Kernel Panic hoặc hệ thống bị treo, dừng tích hợp/merge và phân tích lỗi trước khi tiếp tục; tài liệu nguồn đặc biệt lưu ý kiểm tra xử lý con trỏ trong Bài 3 và Bài 4.
