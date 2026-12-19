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
#include <ctype.h>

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
    /* ===== 参考实现（2026-12-16，终审版） =====
     * 手写初版已保存在 src/todo1-手写初版.c 和 git 历史中。
     *
     * 设计：以 token 为中心 + 原地切分（in-place），零 malloc。
     * 循环不变式：每次进入循环体时，p 之后第一个非空格字符
     *            就是下一个参数的开头（或已到达行尾）。
     * 与 glibc strtok 算法一致（见 string/strtok.c），
     * 但无内部静态状态，天然可重入。
     */
    int argc = 0;
    char *p = line;

    /* 去掉行尾换行符：fgets 会把 '\n' 读进来 */
    size_t n = strlen(line);
    if (n > 0 && line[n - 1] == '\n')
        line[n - 1] = '\0';

    while (*p != '\0') {
        /* 第 1 步：跳过所有空格（消化行首/连续/行尾空格） */
        while (isspace((unsigned char)*p))
            p++;

        /* 第 2 步：后面没东西了（消化空行、纯空格行） */
        if (*p == '\0')
            break;

		/* 第 3 步：存参数（留一个位置给结尾的 NULL） */
		if (argc < MAX_ARGS - 1) {
			argv[argc++] = p;
		}
		/* 满了就丢弃后续参数：静默截断，但绝不越界 */

        /* 第 4 步：走到参数结尾（空格或 '\0'） */
        while (*p != '\0' && !isspace((unsigned char)*p))
            p++;

        /* 第 5 步：原地封口——把空格改成 '\0'，token 独立成串 */
        if (isspace((unsigned char)*p)) {
            *p = '\0';
            p++;
        }
    }

    argv[argc] = NULL;   /* execvp 依赖这个 NULL 判断参数结束 */
    return argc;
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
	if(argv[0] == NULL)
	{
		return -1;
	}
	else if(strcmp(argv[0], "cd") == 0)
	{
		chdir(argv[1]);
		return 1;
	}
	else if(strcmp(argv[0], "exit") == 0)
	{
		exit(0);
		return 0;
	}
	else
	{
		return -1;
	}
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
        /* 调试验证用（TODO 1 验收后删除）：
           [ ] 括号让空格、换行等不可见字符现形 */
        printf("argc = %d\n", argc);
        for (int i = 0; argv[i] != NULL; i++)
            printf("argv[%d] = [%s]\n", i, argv[i]);
        if (argc == 0) continue;
    
        if (is_builtin(argv)) continue;
    
        // 检测是否含 "|"，有则走 execute_pipe，否则 execute
        execute(argv);
        
    }

    return 0;
}
