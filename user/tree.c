include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"

void tree(char *path) {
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
		while(read(fd, &de, sizeof(de)) == sizeof(de)){
			if(de.inum == 0) continue;
			printf("%s\n", de.name);
		}
	}
	close(fd);
}

int main(int arg, char *arg[]) {
	if(arg < 2){
		tree(".");
	} else {
		tree(arg[1]);
	}
	exit(0);
}
