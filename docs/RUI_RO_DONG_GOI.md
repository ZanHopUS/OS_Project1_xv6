# Quản trị rủi ro và quy trình bàn giao

**Dự án:** Đồ án Hệ điều hành — Mở rộng nhân xv6 (RISC-V)

## 1. Ma trận rủi ro kỹ thuật

| Mã | Rủi ro | Mức độ | Xác suất | Biện pháp kiểm soát |
|---|---|---|---|---|
| R-01 | Xung đột mã nguồn trong kernel (`syscall.c`, `sysproc.c`, `proc.h`) | Cao | Rất cao | Tích hợp theo thứ tự: TV3 hoàn tất và merge tracing vào `syscall` trước; sau đó TV4 cập nhật nhánh `syscall` mới nhất rồi mới tích hợp `procinfo`. |
| R-02 | Giải tham chiếu con trỏ User Space trong kernel gây Kernel Panic | Rất cao | Trung bình | Không giải tham chiếu trực tiếp con trỏ user. Dùng `copyin`/`copyout` của xv6 và luôn kiểm tra giá trị trả về. |
| R-03 | Tràn stack do đệ quy thư mục trong bài `tree` | Trung bình | Cao | Giới hạn độ sâu tối đa (`MAX_DEPTH = 30`); không cấp phát mảng lớn cục bộ trong hàm đệ quy. |
| R-04 | Git patch chứa file nhị phân phát sinh (`.o`, `fs.img`) | Rất cao | Thấp | Chạy `make clean` trước khi xuất diff. Script `package.sh` kiểm tra chuỗi `GIT binary patch` trước khi tạo gói. |

## 2. Script đóng gói bài nộp (`package.sh`)

Đặt script Bash ở thư mục gốc repository. Mẫu dưới đây minh họa quy trình dọn file build, xác nhận nhánh, tạo patch so với `upstream/syscall` và đóng gói source cùng báo cáo.

```bash
#!/bin/bash
# ==============================================================================
# package.sh - Tự động dọn rác, xuất patch và đóng gói bài nộp đồ án xv6 (Nhóm 4)
# ==============================================================================
ZIP_NAME="${MSSV_LEAD}_${MSSV_MEM2}_${MSSV_MEM3}_${MSSV_MEM4}.zip"

echo "[1/4] Dọn dẹp mã nguồn biên dịch..."
make clean

echo "[2/4] Kiểm tra trạng thái nhánh Git..."
CURRENT_BRANCH=$(git branch --show-current)
if [ "$CURRENT_BRANCH" != "syscall" ]; then
    echo "LỖI: Bạn phải chuyển về nhánh 'syscall' trước khi đóng gói!"
    exit 1
fi

echo "[3/4] Xuất file Git Patch chuẩn so với upstream/syscall..."
git fetch upstream syscall
git diff upstream/syscall > submission.patch

if grep -q "GIT binary patch" submission.patch; then
    echo "CẢNH BÁO: File patch chứa dữ liệu nhị phân (chưa make clean kỹ)!"
    exit 1
fi

echo "[4/4] Nén gói bài nộp hoàn chỉnh..."
zip -r "$ZIP_NAME" submission.patch Report.pdf Makefile kernel/ user/ -x "*.git*"

echo "=============================================================================="
echo " ĐÓNG GÓI THÀNH CÔNG: $ZIP_NAME"
echo " Kích thước: $(du -h "$ZIP_NAME" | cut -f1)"
echo "=============================================================================="
```

Trước khi sử dụng mẫu, điền các biến `MSSV_LEAD`, `MSSV_MEM2`, `MSSV_MEM3`, `MSSV_MEM4` và bảo đảm `Report.pdf`, lệnh `zip`, remote `upstream` cùng nhánh `syscall` đã sẵn sàng.
