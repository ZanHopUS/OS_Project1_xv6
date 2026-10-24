# Project Charter & Work Breakdown Structure

> Markdown text extracted from the [original Word document](./PROJECT_CHARTER.docx). The DOCX is retained for its original formatting.

TRƯỜNG ĐẠI HỌC KHOA HỌC TỰ NHIÊN - ĐHQG-HCM
KHOA CÔNG NGHỆ THÔNG TIN - BỘ MÔN HỆ ĐIỀU HÀNH
TÀI LIỆU ĐIỀU LỆ DỰ ÁN & PHÂN RÃ CÔNG VIỆC
(PROJECT CHARTER & WORK BREAKDOWN STRUCTURE)
MÔN HỌC: HỆ ĐIỀU HÀNH | ĐỒ ÁN MỞ RỘNG NHÂN XV6 (RISC-V)
| Kho lưu trữ mã nguồn: | https://github.com/ZanHopUS/OS_Project1_xv6 |
| --- | --- |
| Nhánh cơ sở (Base Branch): | syscall (Đồng bộ trực tiếp từ upstream/syscall của MIT) |
| Môn học & Nền tảng: | Hệ điều hành - Hệ điều hành giáo dục xv6 (Kiến trúc RISC-V 64-bit) |
| Cơ cấu nhân sự nhóm: | 4 thành viên (Trịnh Văn Hợp - Lead, Vương Đắc Gia Khiêm, Nguyễn Quang Huy, Lê Duy Tài) |

1. Thông tin chung & Phạm vi dự án (Project Charter)
1.1. Mục tiêu cốt lõi môn học
- Kiến trúc hệ thống: Nắm vững cơ chế phân quyền bảo mật, ranh giới phần cứng giữa chế độ người dùng (User Mode) và chế độ đặc quyền nhân (Supervisor Mode) trên kiến trúc RISC-V 64-bit.
- Kỹ thuật cấp nhân: Làm chủ cơ chế bẫy ngắt (trap), chuyển ngữ cảnh (context switch), quản lý danh sách tiến trình qua cấu trúc struct proc, kỹ thuật truyền tham số qua thanh ghi/ngăn xếp và cơ chế bảo vệ bộ nhớ an toàn (copyin, copyout).
- Chất lượng bàn giao: Hoàn thành chuẩn xác 100% 4 module bài tập theo đặc tả kỹ thuật, đảm bảo toàn bộ mã nguồn biên dịch sạch (Clean Build), vượt qua toàn bộ kịch bản kiểm thử tự động, không rò rỉ tài nguyên hệ thống.
- Tác phong chuyên nghiệp: Áp dụng mô hình phân chia công việc độc lập 1-1 cho 4 thành viên, kiểm soát phiên bản qua Git Workflow, kiểm thử chéo và tự động hóa quy trình xuất patch/đóng gói.
1.2. Danh sách nhân sự & Phân công vai trò tổng quan
Nhóm gồm 4 thành viên, khối lượng công việc được chia đều và có tính chất phân tầng kiến trúc:
| Họ và tên | Vai trò dự án | Phạm vi chính | Trách nhiệm cốt lõi |
| --- | --- | --- | --- |
| Trịnh Văn Hợp | Leader / Tech Lead | Hạ tầng & MOD-01 (xargs) | Quản lý repo Git, bảo vệ nhánh syscall, hiện thực xargs, review code và đóng gói bài nộp. |
| Vương Đắc Gia Khiêm | Lập trình viên (TV2) | MOD-02 (tree) | Hiện thực tiện ích duyệt cây thư mục đệ quy, định dạng thụt lề chuẩn, xử lý chống lặp. |
| Nguyễn Quang Huy | Lập trình viên (TV3) | MOD-03 (tracing) | Hiện thực System Call trace trong Kernel, xử lý bitmask, kế thừa mask tiến trình con trong fork(). |
| Lê Duy Tài | Lập trình viên (TV4) | MOD-04 (procinfo) | Hiện thực System Call procinfo, quét bảng tiến trình proc[], khóa đồng bộ và sao chép an toàn qua copyout(). |

1.3. Đặc tả kỹ thuật 4 Module phân tầng
Đồ án gồm 4 module độc lập tương ứng với 4 bài tập (mỗi module chiếm 2.5 điểm / tổng 10 điểm):
| Mã module | Người phụ trách | Không gian | File chính | Đặc tả kỹ thuật và nghiệm thu |
|---|---|---|---|---|
| MOD-01 — xargs (2.5đ) | Trịnh Văn Hợp (Leader) | User Space | `user/xargs.c`<br>`Makefile` | Đọc stdin qua pipe; tách đối số theo newline; tạo `exec_args[MAXARG]` kết thúc bằng `0`; dùng `fork()`, `exec()` và `wait()`.<br>Đạt: `sh < xargstest.sh` kết thúc với `$ OK`. |
| MOD-02 — tree (2.5đ) | Vương Đắc Gia Khiêm | User Space | `user/tree.c`<br>`Makefile` | Mặc định đường dẫn là `.`; duyệt thư mục bằng `struct dirent` và `fstat()`; đệ quy, bỏ qua `.` và `..`; in thụt lề phân cấp; thống kê file và thư mục. |
| MOD-03 — tracing (2.5đ) | Nguyễn Quang Huy | Kernel Space | `kernel/syscall.h`, `kernel/syscall.c`<br>`kernel/sysproc.c`<br>`kernel/proc.h`, `kernel/proc.c`<br>`user/user.h`, `user/usys.pl` | Đăng ký syscall 22 (`SYS_trace`); thêm `trace_mask` vào `struct proc`; kế thừa mask qua `fork()`; lọc mask và in log dạng `<pid>: syscall <name> -> <ret_val>`.<br>Đạt toàn bộ test trong `user/trace.c`. |
| MOD-04 — procinfo (2.5đ) | Lê Duy Tài | Kernel Space | `kernel/procinfo.h`<br>`kernel/sysproc.c`<br>`kernel/proc.h`, `kernel/proc.c`<br>`kernel/syscall.c`<br>`user/test_procinfo.c` | Định nghĩa `struct procinfo`; đọc tham số bằng `argint()` và `argaddr()`; khóa `proc[i].lock` khi tìm PID; sao chép an toàn bằng `copyout()`; trả `0` nếu hợp lệ, `-1` nếu PID sai. |

2. Cấu trúc phân rã công việc chi tiết (WBS)
Toàn bộ khối lượng công việc được phân rã thành 21 nhiệm vụ kỹ thuật cụ thể, phân định trực tiếp người phụ trách chính và quan hệ phụ thuộc trước - sau:
| Mã WBS | Nội dung nhiệm vụ kỹ thuật | Người phụ trách | Điều kiện phụ thuộc |
| --- | --- | --- | --- |
| 1.0 | Hạ tầng kỹ thuật và thiết lập nền tảng | Trịnh Văn Hợp (Lead) | - |
| 1.1 | Đồng bộ nhánh chuẩn syscall từ MIT upstream, cấu hình WSL2 & Git credentials | Trịnh Văn Hợp | - |
| 1.2 | Thiết lập GitHub Projects (Kanban), nhãn dán công việc (Labels) & phân quyền | Trịnh Văn Hợp | Task 1.1 |
| 1.3 | Soạn thảo tài liệu quản trị đồ án và khung báo cáo | Trịnh Văn Hợp | Task 1.1 |
| 2.0 | Phát triển tiện ích và user space (xargs & tree) | Trịnh Văn Hợp / Vương Đắc Gia Khiêm | Gói 1.0 |
| 2.1 | Cài đặt bộ đệm đọc ký tự và cơ chế fork/exec/wait trong user/xargs.c | Trịnh Văn Hợp | Task 1.1 |
| 2.2 | Đăng ký _xargs vào Makefile, kiểm thử tự động với kịch bản xargstest.sh | Trịnh Văn Hợp | Task 2.1 |
| 2.3 | Hiện thực hàm đọc struct dirent và kiểm tra trạng thái tệp bằng fstat trong user/tree.c | Vương Đắc Gia Khiêm | Task 1.1 |
| 2.4 | Cài đặt giải thuật đệ quy duyệt cây, thụt lề phân cấp và chống lặp vô hạn ('.' & '..') | Vương Đắc Gia Khiêm | Task 2.3 |
| 2.5 | Đăng ký _tree vào Makefile, viết chương trình test so sánh cấu trúc với lệnh ls | Vương Đắc Gia Khiêm | Task 2.4 |
| 3.0 | Phát triển lệnh hệ thống trên kernel space (trace & procinfo) | Nguyễn Quang Huy / Lê Duy Tài | Gói 1.0 |
| 3.1 | Khai báo interface gọi hệ thống SYS_trace trong user.h, usys.pl, syscall.h/c | Nguyễn Quang Huy | Task 1.1 |
| 3.2 | Bổ sung trace_mask vào struct proc, kế thừa mask tiến trình con trong fork() | Nguyễn Quang Huy | Task 3.1 |
| 3.3 | Tạo mảng tên syscall và in log điều phối tại hàm trap syscall() | Nguyễn Quang Huy | Task 3.2 |
| 3.4 | Chạy kịch bản kiểm thử với trace 32 grep hello README, tối ưu mã nguồn | Nguyễn Quang Huy | Task 3.3 |
| 3.5 | Khai báo struct procinfo, đăng ký syscall procinfo vào bảng phân phối kernel | Lê Duy Tài | Task 1.1 |
| 3.6 | Cài đặt quét bảng proc[], khóa an toàn lock, sao chép metadata bằng copyout | Lê Duy Tài | Task 3.5 |
| 3.7 | Hiện thực chương trình user space test_procinfo.c kiểm tra các trạng thái tiến trình | Lê Duy Tài | Task 3.6 |
| 4.0 | Tích hợp hệ thống , báo cáo kỹ thuật và bàn giao | Cả 4 thành viên | Gói 2.0, 3.0 |
| 4.1 | Chạy kiểm thử tích hợp 4 module trên nhánh syscall và stress test hệ thống (usertests) | Cả 4 thành viên | Task 2.2, 2.5, 3.4, 3.7 |
| 4.2 | Tổng hợp nội dung báo cáo: Sơ đồ luồng, giải thuật và ảnh chụp terminal nghiệm thu | Cả 4 thành viên | Task 4.1 |
| 4.3 | Đóng băng mã nguồn (Code Freeze), xuất submission.patch và đóng gói zip 4 MSSV | Trịnh Văn Hợp | Task 4.2 |

3. Tiêu chuẩn nghiệm thu hoàn thành (Definition of Done - DoD)
Để đảm bảo chất lượng kỹ thuật cao nhất cho bài nộp, một nhiệm vụ chỉ được xem là hoàn tất và đủ điều kiện gộp mã nguồn vào nhánh chính syscall khi đáp ứng trọn vẹn 4 tiêu chuẩn khắt khe:
- 1. Biên dịch sạch (Clean Build): Lệnh 'make clean && make qemu' biên dịch thành công 100%, không phát sinh bất kỳ lỗi hoặc cảnh báo (warning) nào từ trình biên dịch riscv64-linux-gnu-gcc.
- 2. Kiểm thử hợp lệ (Automated Test Passed): Vượt qua toàn bộ kịch bản kiểm thử tự động của module tương ứng mà không bị treo, crash hay lặp vô tận.
- 3. An toàn bộ nhớ (Memory Safety): Không để xảy ra rò rỉ bộ nhớ hoặc truy cập con trỏ hoang; chạy kịch bản chịu tải toàn diện 'usertests' trên máy ảo không phát sinh lỗi Kernel Panic.
- 4. Phê duyệt mã nguồn (Peer Reviewed): Mã nguồn được gửi qua Pull Request, được Tech Lead (Trịnh Văn Hợp) rà soát kỹ lưỡng và chấp thuận merge chính thức.
