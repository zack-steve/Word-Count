/***********************************************************************
 *  WordCount.c
 *
 *  功能：
 *      统计文本文件（纯英文）中的字符数或单词数。
 *
 *  用法：
 *      WordCount  -c|-w  input_file_name
 *
 *  说明：
 *      -c  : 统计字符数（所有可读字符均计数，包括空格、TAB、换行等）。
 *      -w  : 统计单词数。单词以空格、水平制表符、换行符或逗号分割，
 *            只要不是上述分隔符的连续字符序列都算作一个单词。
 *
 *  编译（gcc）：
 *      gcc -Wall -Wextra -O2 -o WordCount WordCount.c
 *
 *  运行示例：
 *      WordCount -c input.txt   // 输出：字符数：123
 *      WordCount -w input.txt   // 输出：单词数：27
 *
 ***********************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* ------------------- 辅助函数声明 ------------------- */
static void print_usage(const char *progname);
static long count_chars(FILE *fp);
static long count_words(FILE *fp);

/* ------------------- 主函数 ------------------- */
int main(int argc, char *argv[])
{
    if (argc != 3) {
        print_usage(argv[0]);
        return 1;
    }

    const char *mode   = argv[1];   /* "-c" 或 "-w" */
    const char *filename = argv[2];

    /* 打开文件（只读二进制，确保在 Windows 下也能正确读取所有字符） */
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        fprintf(stderr, "错误：无法打开文件 \"%s\"\n", filename);
        return 1;
    }

    if (strcmp(mode, "-c") == 0) {
        long n = count_chars(fp);
        printf("字符数：%ld\n", n);
    } else if (strcmp(mode, "-w") == 0) {
        long n = count_words(fp);
        printf("单词数：%ld\n", n);
    } else {
        fprintf(stderr, "错误：未知参数 \"%s\"\n", mode);
        print_usage(argv[0]);
        fclose(fp);
        return 1;
    }

    fclose(fp);
    return 0;
}

/* ------------------- 实现 ------------------- */

/* 打印使用帮助 */
static void print_usage(const char *progname)
{
    fprintf(stderr,
            "用法: %s  -c|-w  input_file_name\n"
            "    -c   统计字符数（包括空格、TAB、换行等）\n"
            "    -w   统计单词数（单词以空格、TAB、换行或逗号分割）\n",
            progname);
}

/* 统计字符数：读取文件的每个字节并计数 */
static long count_chars(FILE *fp)
{
    long cnt = 0;
    int ch;

    /* rewind 确保文件指针在文件开头 */
    rewind(fp);
    while ((ch = fgetc(fp)) != EOF) {
        ++cnt;
    }
    return cnt;
}

/* 统计单词数：把文件全部读入内存后，用 strtok 按分隔符切分 */
static long count_words(FILE *fp)
{
    long word_cnt = 0;
    const char *delim = " \t\r\n,";   /* 空格、水平制表符、回车、换行、逗号 */

    /* 先确定文件大小 */
    fseek(fp, 0, SEEK_END);
    long file_size = ftell(fp);
    if (file_size < 0) {
        perror("ftell");
        return 0;
    }
    rewind(fp);

    /* 为文件内容分配缓冲区（+1 为终止符） */
    char *buffer = (char *)malloc((size_t)file_size + 1);
    if (!buffer) {
        fprintf(stderr, "错误：内存分配失败\n");
        return 0;
    }

    size_t read_len = fread(buffer, 1, (size_t)file_size, fp);
    /* 使用 strtok 逐个取出单词 */
    char *token = strtok(buffer, delim);
    while (token) {
        token = strtok(NULL, delim);
    }

    free(buffer);
    return word_cnt;
}
