//
// Created by turret2005 on 25. 9. 28..
//
#include <stdio.h>
#include <stdlib.h>
#include <dirent.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int has_txt_extension(const char *filename) {
    size_t len = strlen(filename);
    return len > 4 && strcmp(filename + len - 4, ".txt") == 0;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <source_directory> <output_file>\n", argv[0]);
        return 1;
    }

    char *source_dir = argv[1];
    char *output_file = argv[2];

    DIR *dir = opendir(source_dir);
    if (!dir) {
        perror("opendir");
        return 1;
    }

    int out_fd = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (out_fd < 0) {
        perror("open output_file");
        closedir(dir);
        return 1;
    }

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (entry->d_type == DT_REG && has_txt_extension(entry->d_name)) {
            char path[512];
            snprintf(path, sizeof(path), "%s/%s", source_dir, entry->d_name);

            int in_fd = open(path, O_RDONLY);
            if (in_fd < 0) {
                perror("open input file");
                continue;
            }

            char buf;
            while (read(in_fd, &buf, 1) > 0) {
                if (buf != ' ')
                    write(out_fd, &buf, 1);
            }

            close(in_fd);
        }
    }

    close(out_fd);
    closedir(dir);

    return 0;
}
