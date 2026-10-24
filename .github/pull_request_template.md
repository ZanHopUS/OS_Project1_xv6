###  Thông tin công việc
- **Task WBS:**
- **Liên kết Issue:** Closes #

###  Phạm vi can thiệp
- [ ] User space (`user/xargs.c`, `user/tree.c`, `user/*.c`)
- [ ] Kernel space (`kernel/syscall.c`, `kernel/sysproc.c`, `kernel/proc.c`, `kernel/*.h`)
- [ ] Cấu hình & Build (`Makefile`, `usys.pl`)
- [ ] Tài liệu & Báo cáo (`docs/`, `*.pdf`, `*.md`)

###  Bằng chứng kiểm thử
- **Lệnh thực thi:**
- **Kết quả đạt được:**

###  Tiêu chuẩn DoD (Tech Lead rà soát trước khi Merge)
- [ ] Đã chạy `make clean && make qemu` biên dịch sạch (không warning/error).
- [ ] Đã kiểm tra `git status` không chứa file rác nhị phân (`.o`, `.d`, `fs.img`, thực thi kernel).
- [ ] Các commit tuân thủ đúng định dạng: `<loại>(<mã_task>): <nội dung> #<issue>`.
