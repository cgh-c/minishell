# minishell

一个用 C 实现的简化版 Shell，目标是回答一个问题：

> Linux 中，一条命令是如何被执行的？

## 功能目标

- [ ] REPL：提示符 + 读取输入（已搭好）
- [ ] 命令解析：把一行输入切成 argv
- [ ] 内建命令：`cd`、`exit`
- [ ] 外部命令：fork + exec 执行（如 `ls -l /tmp`）
- [ ] 单管道：`ls | grep txt`
- [ ] 输出重定向：`ls > out.txt`
- [ ] 内存干净：`valgrind` 检查零泄漏

## 里程碑（建议 3 周）

| 周 | 里程碑 | 验收 |
|---|---|---|
| W1 | M1 解析 + M2 执行外部命令 | `ls -l /tmp` 能跑 |
| W2 | M3 内建命令 + M4 管道 | `cd /tmp`、`ls \| grep txt` 能用 |
| W3 | M5 重定向 + valgrind + 博客 | 博客《Linux 中一条命令是如何被执行的》发布 |

## 构建与运行

```bash
make
./mysh
```

## 调试工具

```bash
strace -f ./mysh      # 观察 fork/exec/pipe/dup2 的真实发生顺序
valgrind --leak-check=full ./mysh
```

## 纪律

1. 每完成一层立即提交，项目任何时刻保持"能编译、能跑"。
2. 卡壳超过半天再求助，求助时描述现象而不是要答案。
3. 功能范围以上面清单为准，不蔓延。
