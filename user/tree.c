#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"

void tree_recursive(char *path, int depth) {
	char buf[512], *p; // mảng ký tự buffer để lưu chuỗi đường dẫn hoàn chỉnh, p là con trỏ dùng để đánh dấu vị trí nối tiếp trong mảng buf 
	int fd; // mã định danh của file
	struct dirent de; // cấu trúc chứa thông tin của từng mục con nằm trong thư mục
	struct stat st; // cấu trúc lưu trữ thông tin trạng thái của tệp/thư mục
	
	// Mở thư mục bằng hàm open()
	if((fd = open(path, 0)) < 0){
		printf("tree: cannot open %s\n", path);
		return;
	}

	// Kiểm tra trạng thái bằng hàm fstat()
	if(fstat(fd, &st) < 0){
		printf("tree: cannot stat %s\n", path);
		close(fd);
		return;
	}

	// Đọc các entry trong thư mục bằng struct dirent
	if(st.type == T_DIR){
		if(strlen(path) + 1 + DIRSIZ + 1 > sizeof(buf)){
			printf("tree: path too long\n");
			close(fd);
			return;
		}
		strcpy(buf, path);
		p = buf + strlen(buf);
		*p++ = '/';

		while(read(fd, &de, sizeof(de)) == sizeof(de)){
			if(de.inum == 0) continue;

			// Bỏ qua . và .. để tránh lặp vô tận
			if(strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0) continue;
			
			// Xây đường dẫn parent/child	
			memmove(p, de.name, DIRSIZ);
			p[DIRSIZ] = 0;

			struct stat st_child;
			if(stat(buf, &st_child) < 0) {
				printf("tree: cannot stat %s\n", buf);
				continue;
			}

			// In thụt lề dựa vào depth
			for(int i = 0; i < depth; i++) {
				printf("  ");
			}

			// Nếu là thư mục thì in kèm / và gọi đệ quy
			if(st_child.type == T_DIR) {
				printf("%s/\n", de.name);
				tree_recursive(buf, depth + 1);
			} else {
				printf("%s\n", de.name);
			}
		}
	} else {
		for(int i = 0; i < depth; i++) {
			printf("  ");
		}
		printf("%s\n", path);
	}
	close(fd);
}

int main(int argc, char *argv[]) {
	if(argc < 2){
		tree_recursive(".", 0);
	} else {
		tree_recursive(argv[1], 0);
	}
	exit(0);
}
