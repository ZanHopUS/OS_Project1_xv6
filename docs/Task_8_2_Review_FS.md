# 8.2 · Kiểm tra hồi quy và thu hồi tài nguyên File System

Ngày 19/12/2026 · VT4 Lê Duy Tài · Người review dự kiến: VT3 Nguyễn Quang Huy

**Đạt kiểm thử kỹ thuật trên `p2/fs`, commit `b101388fc0ffd5e9e0a6af1cec86488e84a9e766`.**

## Hồi quy

Log task 8.1 ghi nhận `bigfile` ghi và đọc lại 65.803 block, sau đó chạy `rm big.file` và `usertests`. Kết quả cuối là `ALL TESTS PASSED`. Các bài truncate1–3, writebig, unlinkread, manywrites, diskfull và outofinodes đều đạt. Hai bài cuối cố ý làm cạn tài nguyên.

Trong phép đo trước khi merge, số block đã dùng tăng từ 857 lên 66.918 rồi trở về 857 sau unlink. Chênh lệch 66.061 gồm 65.803 block dữ liệu và 258 block địa chỉ. Mã nguồn commit 75abe14 của lần đo này trùng với bản tích hợp b101388.

## Thử nghiệm bổ sung trên bản tích hợp

Dùng bản sao từ git archive và ổ đĩa riêng 200.000 block. Lệnh build là `make -j4 kernel/kernel fs.img XCFLAGS='-DSOL_FS -DLAB_FS -Wno-error=unused-but-set-variable -Wno-error=incompatible-pointer-types'` để hai cảnh báo GCC 16 trong usertests.c không chặn build. Giữ nguyên mã nguồn và grader.

Trong QEMU, sau mỗi lệnh, đợi shell trả dấu nhắc rồi đọc bitmap từ fs.img theo bmapstart trong superblock. So sánh trực tiếp toàn bộ 25.000 byte bitmap. Log task 8.2 lưu số block đang dùng và SHA-256 của bitmap.

| Lệnh trong xv6 | Block đang dùng | Quan sát |
|---|---:|---|
| Khởi động | 857 | Mốc ban đầu |
| `cat sh sh sh sh sh sh > seed` | 1.201 | Tạo tệp nguồn |
| `cat seed seed > probe` | 1.887 | 698.208 byte, inode 22 |
| `> probe` | 1.201 | Cùng inode 22, còn 0 byte, bitmap khớp trước khi tạo probe |
| `cat seed seed > probe` | 1.887 | Cấp phát lại đúng tập block lần đầu |
| `rm probe` | 1.201 | Thu hồi đủ 686 block |
| `rm seed` | 857 | Bitmap trùng từng byte với mốc ban đầu |

Tệp probe dùng 682 block dữ liệu và 4 block địa chỉ gồm một bảng đơn, một bảng kép và hai bảng con. Thử nghiệm đi qua ranh giới giữa hai bảng con. Trong [sh.c](../user/sh.c#L390), chuyển hướng `>` mở tệp với O_TRUNC, gọi [itrunc](../kernel/sysfile.c#L363) mà vẫn giữ tệp.

## Review mã nguồn

- [fs.h](../kernel/fs.h#L27) và [file.h](../kernel/file.h#L29) cùng dùng 13 ô địa chỉ. Các khoảng block logic là 0–10, 11–266 và 267–65.802. [writei](../kernel/fs.c#L568) chặn ghi vượt MAXFILE.
- [bmap](../kernel/fs.c#L383) trừ hai vùng đầu rồi chia và lấy dư cho 256 để chọn bảng con và mục dữ liệu. Khi hết block lúc cấp bảng con, hàm trả buffer cha trước khi trả 0. Các thay đổi bảng địa chỉ được ghi log.
- [itrunc](../kernel/fs.c#L461) bỏ qua địa chỉ 0, giải phóng dữ liệu trước bảng con rồi tới bảng gốc. Mỗi bread có brelse tương ứng. Hàm xóa địa chỉ trong inode, đặt size về 0 và gọi iupdate. [iput](../kernel/fs.c#L341) chỉ thu hồi khi hết liên kết và không còn tham chiếu khác.

Không phát hiện lỗi chặn nghiệm thu trong các đường xử lý đã kiểm tra. Bitmap đo cấp phát trên đĩa. Việc trả buffer được rà qua mã nguồn và kiểm thử hồi quy, chưa đo trực tiếp số tham chiếu trong RAM.

## Trích log kiểm tra bitmap

Mỗi dòng ghi số block đang dùng và SHA-256 của bitmap sau lệnh tương ứng.

```text
xv6 kernel is booting

init: starting sh
$ used=857 sha256=9e1e53bdc8466dcffbe2c39f9a0d27e1ba6b67b680e0fb6c0d16eee52bc6de4b
cat sh sh sh sh sh sh > seed
$ used=1201 sha256=e6b24d7be8dabc18d7a15e7187b5145a699c4b8c0ab36be995fafdf82cb5795c
cat seed seed > probe
$ used=1887 sha256=bf9ffc38fb51dc215fcf5d34e2d1aa145a13d4e497df70f3ad49aa412e0cd64e
ls probe
probe          2 22 698208
$ used=1887 sha256=bf9ffc38fb51dc215fcf5d34e2d1aa145a13d4e497df70f3ad49aa412e0cd64e
> probe
$ used=1201 sha256=e6b24d7be8dabc18d7a15e7187b5145a699c4b8c0ab36be995fafdf82cb5795c
ls probe
probe          2 22 0
$ used=1201 sha256=e6b24d7be8dabc18d7a15e7187b5145a699c4b8c0ab36be995fafdf82cb5795c
cat seed seed > probe
$ used=1887 sha256=bf9ffc38fb51dc215fcf5d34e2d1aa145a13d4e497df70f3ad49aa412e0cd64e
rm probe
$ used=1201 sha256=e6b24d7be8dabc18d7a15e7187b5145a699c4b8c0ab36be995fafdf82cb5795c
rm seed
$ used=857 sha256=9e1e53bdc8466dcffbe2c39f9a0d27e1ba6b67b680e0fb6c0d16eee52bc6de4b
PASS
```
