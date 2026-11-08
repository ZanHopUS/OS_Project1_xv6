# Kế hoạch kiểm thử xv6

## Test theo module

| Module | Lệnh / dữ liệu | Kết quả mong đợi |
|---|---|---|
| `xargs` | `echo hello too \| xargs echo bye` | In `bye hello too`. |
| `xargs` | `sh < xargstest.sh` | Kịch bản hoàn tất, dòng cuối `$ OK`. |
| `tree` | Tạo thư mục có file và thư mục con, rồi chạy `tree <directory>`. | In cả thư mục gốc, phân cấp/thụt lề đúng, thư mục có `/`, thống kê gồm cả thư mục gốc. |
| `tree` | `tree README` | In file đơn và thống kê một file, không crash. |
| `tree` | `tree /not-a-real-path` | Báo lỗi mở đường dẫn và trả mã lỗi khác 0. |
| `tree` | Duyệt cây có độ sâu lớn hơn 30. | Báo vượt giới hạn độ sâu, kết thúc khác 0 và không tiếp tục đệ quy sâu hơn. |
| `tracing` | `trace 32 grep hello README` | Chỉ trace syscall `read` (`32 = 2^5`). |
| `tracing` | `trace 2147483647 grep hello README` | Trace syscall của tiến trình và tiến trình con. |
| `procinfo` | `test_procinfo <pid_hop_le>` | In đúng PID, PPID, trạng thái và `sz`. |
| `procinfo` | `test_procinfo 9999` | Trả `-1`, kernel không treo. |

## Kiểm thử tích hợp

1. Build và khởi động: `make clean && make qemu`.
2. Trong shell xv6, chạy `usertests`.
3. Đạt khi hoàn tất với `ALL TESTS PASSED`, không Kernel Panic hoặc treo.
4. Nếu test lỗi, dừng tích hợp và xử lý trước khi merge.

Tiêu chí hoàn thành chung xem tại [Project Charter](./PROJECT_CHARTER.md).
