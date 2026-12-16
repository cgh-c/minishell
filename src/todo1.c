/*
 * mysh - a mini shell
 *
 * 骨架已搭好：主循环可用，回显输入。
 * 你的任务是从 TODO 1 开始，逐层实现。不要跳层。
 *
 * 建议实现顺序：
 *   TODO 1  解析   (split_line)      —— 本项目的 C 语言训练场
 *   TODO 2  内建   (is_builtin)      —— 想清楚 cd 为什么不能 fork
 *   TODO 3  执行   (execute)         —— fork + exec + wait，项目灵魂
 *   TODO 4  管道   (execute_pipe)    —— pipe + dup2，做完这层再谈别的
 *   TODO 5  重定向 (可选，做完管道自然会的)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_LINE 1024
#define MAX_ARGS 64

/*
 * TODO 1: 把一行输入按空白切分成参数数组。
 *
 * 输入:  line  —— 例如 "ls -l /tmp\n"
 * 输出:  argv  —— 例如 {"ls", "-l", "/tmp", NULL}
 * 返回:  参数个数
 *
 * 要求：
 *   - argv 最后一个元素必须是 NULL（想一想：谁依赖这个 NULL？）
 *   - 提示：strtok 可用，但请先搞清楚它做了什么"手脚"，
 *     为什么有人说它危险。想清楚再用，或者自己写切分。
 *   - 先处理掉行尾的换行符。不去掉会发生什么？试一次再修。
 */
int split_line(char *line, char *argv[])
{
    /* 你的代码 */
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
	if (n > 0 && line[n - 1] == '\n') // 最后一个【有效字符】
	{
			line[n - 1] = '\0';
	}

	while (*index != '\0')
	{
		if(*index == ' ') //找到第一个参数了
		{
			offset = index - line;
			len = offset + 1;
			char *sub = malloc(offset + 1); // 给'\0'空间
			memcpy(sub, line, len - 1); //不需要空格
			sub[len - 1] = '\0';
			line = index + 1;
			argv[argv_count] = sub;
			argv_count++;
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
	}

	argv_count++; 
	argv[argv_count] = NULL; //给最后一个参数赋值为NULL

 	return argv_count;
}



/*
 * TODO 2: 判断并执行内建命令（cd / exit）。
 *
 * 返回: 1 表示"这是内建命令，已处理"；0 表示不是。
 *
 * 动手前先回答（写在代码注释里，面试会问）：
 *   为什么 cd 不能用 fork + exec 实现？
 */
int is_builtin(char *argv[])
{
    /* 你的代码：处理 cd 和 exit */
    (void)argv;
    return 0;
}

/*
 * TODO 3: 执行一条外部命令（无管道）。
 *
 * 伪代码（自己先别看，写不出来再对照）：
 *
 *   pid = fork()
 *   if (pid == 0) {            // 子进程
 *       execvp(argv[0], argv)  // 把自己替换成目标程序
 *       perror(...)            // 能走到这说明 exec 失败了，为什么？
 *       exit(1)
 *   } else {                   // 父进程
 *       waitpid(pid, ...)      // 等子进程结束
 *   }
 *
 * 要搞懂的问题：
 *   - fork 之后为什么"一个函数返回两次"？两个返回值分别是什么？
 *   - exec 成功后，它下面的代码还会执行吗？为什么？
 */
void execute(char *argv[])
{
    /* 你的代码 */
    (void)argv;
}

/*
 * TODO 4: 执行单管道命令，例如 "ls | grep txt"。
 *
 * 先想清楚再写（这是本层真正的作业，代码只是翻译）：
 *   1. pipe() 给你两个 fd，哪个是读端、哪个是写端？
 *   2. fork 两个子进程，左边那个 dup2 什么？右边那个 dup2 什么？
 *   3. 每个子进程里，pipe 的"另一端"要不要 close？不关会怎样？
 *      （不关的后果非常经典，值得故意踩一次再修）
 *   4. 父进程要 close 哪些 fd？wait 几个子进程？
 *
 * 卡住时：strace -f ./mysh，亲眼看你创造的系统调用序列。
 */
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

        /* ---- 你的主流程（TODO 1 完成后启用） ---- */
    
        int argc = split_line(line, argv);
        if (argc == 0) continue;
    
        if (is_builtin(argv)) continue;
    
        // 检测是否含 "|"，有则走 execute_pipe，否则 execute
        execute(argv);
        
    }

    return 0;
}
