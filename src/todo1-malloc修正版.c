/*
 * todo1-malloc修正版.c
 *
 * 在你的手写初版（src/todo1-手写初版.c）基础上做【最小修改】修正。
 * 保留你的结构：index 遍历 + offset 计算 + malloc 复制 + 末尾单独处理。
 * 每处修正用【修正N】标出，对应 docs/01-TODO1-踩坑与重构.md 的坑编号。
 *
 * 编译：gcc -Wall -Wextra -g -o todo1-malloc src/todo1-malloc修正版.c
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_LINE 1024
#define MAX_ARGS 64

int split_line(char *line, char *argv[])
{
	/*
		2026年12月14日14:51:49
		1.思路：从左往右遍历字符串，for，i从0到n，或者while，条件是当前字符不为null
		2.找到空格后（空格的ascii码，或者line == ' '），把index到i放到argv[j]中，index和j一开始等于0，index=i，j++
		3.经过这个过程之后，argv[0]到argv[j]就是所有空格分开的参数了
	*/
	char *index = line;
	int argv_count = 0;
	int offset;
	int len;

	size_t n = strlen(line);
	if (n > 0 && line[n - 1] == '\n') // 最后一个【有效字符】——你改对了，保留
	{
			line[n - 1] = '\0';
	}

	while (*index != '\0')
	{
		if(*index == ' ') //找到空格，说明一个参数结束了
		{
			offset = index - line;

			/* 【修正1】空参数守卫：连续空格/行首空格时 offset==0，
			   不能 malloc 一个空串存进去 */
			if (offset > 0)
			{
				len = offset + 1;
				char *sub = malloc(offset + 1); // 给'\0'空间
				memcpy(sub, line, len - 1);     // 只拷参数本身（你已修对）
				sub[len - 1] = '\0';            // 封口（你已修对）

				/* 【修正2】数组容量守卫：argv 最后一个位置要留给 NULL */
				if (argv_count < MAX_ARGS - 1)
				{
					argv[argv_count] = sub;
					argv_count++;
				}
				else
				{
					free(sub); // 装不下就丢弃，但 malloc 的内存必须还回去
				}
			}
			line = index + 1;   // 无论存不存，都要前进（这句话位置你原本就对）
		}
		index++;
	}

	/* 还有最后一个没处理 */
	offset = index - line;

	if(offset > 0)
	{
		len = offset + 1;
		char *sub = malloc(offset + 1);
		memcpy(sub, line, len - 1);
		sub[len - 1] = '\0';
		argv[argv_count] = sub;
		argv_count++;   /* 【修正3】挪进 if 里面：空行时不能假装存了一个参数 */
	}

	argv[argv_count] = NULL; // 给最后一个参数赋值为NULL

 	return argv_count;
}

/*
 * 【修正4】malloc 版的"税"：每个 malloc 都必须有对应的 free。
 * 解析完一轮、参数用完后统一释放。
 */
void free_args(char *argv[])
{
	for (int i = 0; argv[i] != NULL; i++)
		free(argv[i]);
}

int is_builtin(char *argv[])
{
    /* 你的代码：处理 cd 和 exit */
    (void)argv;
    return 0;
}

void execute(char *argv[])
{
    /* 你的代码 */
    (void)argv;
}

void execute_pipe(char *argv1[], char *argv2[])
{
    /* 你的代码 */
    (void)argv1; (void)argv2;
}

int main(void)
{
    char line[MAX_LINE];
    char *argv[MAX_ARGS];

    while (1) {
        printf("mysh> ");
        fflush(stdout);

        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("\n");   /* Ctrl+D 退出 */
            break;
        }

        /* ---- 阶段 0：回显，验证输入读取（跑通后就删掉） ---- */
        printf("you typed: %s", line);

        int argc = split_line(line, argv);

        /* 调试验证用：[] 括号让不可见字符现形 */
        printf("argc = %d\n", argc);
        for (int i = 0; argv[i] != NULL; i++)
            printf("argv[%d] = [%s]\n", i, argv[i]);

        /* 【修正4配套】main 的流转改了结构：
           原版两个 continue 会跳过释放，每条 malloc 的内存都会泄漏。
           现在统一收口：用完后必走 free_args。 */
        if (argc > 0) {
            if (!is_builtin(argv)) {
                execute(argv);
            }
            free_args(argv);
        }
    }

    return 0;
}
