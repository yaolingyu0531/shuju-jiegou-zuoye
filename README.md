# 数据结构 · 作业1：线性表 —— 模仿 QQ 音乐播放器

本仓库为课程作业 **“作业1 - 线性表 - 模仿QQ音乐播放器”** 的代码提交。

程序使用 C 语言实现了一个控制台版简易音乐播放器，核心数据结构：

- **单链表** —— 管理歌曲列表
- **链式队列** —— 管理播放队列
- **链式栈** —— 管理播放历史

## 目录结构

```
data-structure/
├── README.md
└── music-play/
    └── music_player.c
```

## 编译与运行

### Windows（MinGW gcc / Dev-C++）

```bash
cd music-play
gcc music_player.c -o music_player.exe -fexec-charset=GBK
./music_player.exe
```

> 如果终端本身使用 UTF-8 编码（例如 Windows Terminal），可以去掉 `-fexec-charset=GBK`：
>
> ```bash
> gcc music_player.c -o music_player.exe
> ```

### Linux / macOS

```bash
cd music-play
gcc music_player.c -o music_player -Wall -Wextra -std=c11
./music_player
```

## 功能

- **歌曲管理**：添加歌曲、删除歌曲、修改歌曲、查询歌曲、显示所有歌曲、按名称排序
- **播放队列管理**：将歌曲加入播放队列、显示队列、清空队列、随机打乱队列
- **播放历史**：查看播放历史（栈结构，最后播放的歌曲排在最前）
- **播放歌曲**：从播放队列出队一首并加入播放历史
- **随机播放**：从歌曲列表中随机选择一首并加入播放历史

## 数据结构与主要函数

| 模块 | 数据结构 | 主要函数 |
| --- | --- | --- |
| 歌曲列表 | 单链表 `ListNode` | `createListNode`、`addSongToList`、`findSongInList`、`deleteSongFromList`、`displayAllSongs`、`modifySongInList`、`sortSongsByName`、`getListLength`、`getRandomSong` |
| 播放队列 | 链式队列 `Queue` / `QueueNode` | `initQueue`、`enqueue`、`dequeue`、`displayQueue`、`clearQueue`、`shuffleQueue` |
| 播放历史 | 链式栈 `Stack` / `StackNode` | `initStack`、`push`、`pop`、`displayStack`、`clearStack` |
| 交互 | — | `inputSong`、`showMainMenu`、`showSongMenu`、`showQueueMenu`、`readLine`、`readInt` |

## 实现说明

- 主菜单选项 **5** 使用 `getRandomSong` 从歌曲列表中随机选择并播放，同时计入播放历史。
- 播放队列乱序使用 Fisher-Yates 洗牌算法（`shuffleQueue`）。
- 修改歌曲、按名称排序等文档中标记为“可选”的功能也已实现。
- 输入使用 `fgets` 按行读取，能够处理行尾换行符和非法数字输入；程序正常退出时会释放链表、队列和栈占用的全部动态内存。
- 所有字符串字段的长度由 `MAX_NAME_LEN`、`MAX_ARTIST_LEN`、`MAX_ALBUM_LEN` 三个宏统一控制。

## 提交信息

- 课程：数据结构
- 作业：作业1 - 线性表 - 模仿QQ音乐播放器
- 源文件：`music-play/music_player.c`
