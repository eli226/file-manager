#include <stdio.h>
#include "os_file.h"

int main() {
    file_manager_t fm;
    setup_file_manager(&fm);
    printf("create %d\n", fm.create(1000));
    printf("create dir %d\n", fm.create_dir("dir1"));
    printf("create dir %d\n", fm.create_dir("dir1/dir2"));
    printf("create dir %d\n", fm.create_dir("dir1/dir2/dir3"));
    printf("create file %d\n", fm.create_file("dir1/dir2/file1", 10));
    printf("create file %d\n", fm.create_file("dir1/file2", 90));
    printf("create dir %d\n", fm.create_dir("/dir4"));
    printf("create dir %d\n", fm.create_dir("dir1/dir2/dir3/dir4"));
    printf("create dir %d\n", fm.create_dir("dir1/dir2/dir3/dir4/dir5"));
    printf("create dir %d\n", fm.create_dir("/dir1/dir2/dir3/dir4/dir5/dir6"));
    printf("cd %d\n", fm.change_dir("/dir1/dir2/dir3/dir4/dir5/dir6"));
    char* dst = (char*)calloc(129, 1);
    fm.get_cur_dir(dst);
    fm.change_dir("/dir1");
    printf("remove file2 %d\n", fm.remove("file2", 0));
    printf("%s\n", dst);
    printf("\n");
    printf("change to dir1/dir2 %d\n", fm.change_dir("/dir1/dir2"));
    printf("change to dir1 %d\n", fm.change_dir("/dir1"));
    fm.get_cur_dir(dst);
    printf("%s\n", dst);
    printf("change to dir2 %d\n", fm.change_dir("../dir1/dir2"));
    for (int i = 0; i < 129; i++) dst[i] &= 0;
    fm.get_cur_dir(dst);
    printf("%s\n", dst);
    printf("create dir3 %d\n", fm.create_dir("../../dir3"));
    printf("create f3 %d\n", fm.create_file("/dir3/f3", 5));
    printf("remove file2 %d\n", fm.remove("file2", 0));
    printf("remove dir1 %d\n", fm.remove("/dir1/dir2/..", 0));
    printf("remove dir1 %d\n", fm.remove("/dir1/dir2/..", 1));
    printf("remove / %d\n", fm.remove("/", 0));
    printf("list %d\n", fm.list("..",0));
    printf("list %d\n", fm.list("dir1",0));
    printf("list %d\n", fm.list(".",0));
    printf("list %d\n", fm.list("./dir11/file.txt",0));
    printf("list %d\n", fm.list("./file11.txt",0));
    for (int i = 0; i < 129; i++) dst[i] &= 0;
    fm.get_cur_dir(dst);
    printf("%s\n", dst);
    printf("destroy fm %d\n",
    fm.destroy());
    free(dst);
    return 0;
}