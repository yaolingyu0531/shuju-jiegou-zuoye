/*
 * 作业1 - 线性表 - 模仿QQ音乐播放器
 * 数据结构课程作业
 *
 * 说明：
 *   - 歌曲列表使用单链表管理
 *   - 播放队列使用链式队列管理
 *   - 播放历史使用链式栈管理
 *
 * 编译（Windows + MinGW，控制台使用 GBK 编码）：
 *   gcc music_player.c -o music_player.exe -fexec-charset=GBK
 * 编译（Linux / macOS / UTF-8 终端）：
 *   gcc music_player.c -o music_player
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LEN 100      /* 歌曲名称最大长度 */
#define MAX_ARTIST_LEN 100    /* 歌手名称最大长度 */
#define MAX_ALBUM_LEN 100     /* 专辑名称最大长度 */

/* 歌曲信息结构体 */
typedef struct {
    char name[MAX_NAME_LEN];
    char artist[MAX_ARTIST_LEN];
    char album[MAX_ALBUM_LEN];
} Song;

/* 链表节点（歌曲列表） */
typedef struct ListNode {
    Song song;
    struct ListNode* next;
} ListNode;

/* 队列节点（播放队列） */
typedef struct QueueNode {
    Song song;
    struct QueueNode* next;
} QueueNode;

/* 队列结构体 */
typedef struct Queue {
    QueueNode* front;
    QueueNode* rear;
    int size;
} Queue;

/* 栈节点（播放历史） */
typedef struct StackNode {
    Song song;
    struct StackNode* next;
} StackNode;

/* 栈结构体 */
typedef struct Stack {
    StackNode* top;
    int size;
} Stack;

/* ==================== 输入辅助函数 ==================== */

/* 读取一行文本：去掉行尾换行符；若输入超长，则丢弃该行剩余字符 */
static void readLine(char* buffer, size_t size) {
    size_t len;

    if (size == 0) {
        return;
    }
    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }

    len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[--len] = '\0';
        if (len > 0 && buffer[len - 1] == '\r') {
            buffer[len - 1] = '\0';
        }
    } else {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* 丢弃超长部分 */
        }
        if (len > 0 && buffer[len - 1] == '\r') {
            buffer[len - 1] = '\0';
        }
    }
}

/* 读取一个整数，成功返回 1；遇到输入结束（EOF）返回 0 */
static int readInt(int* value) {
    char line[128];

    while (1) {
        char* end = NULL;
        long parsed;

        readLine(line, sizeof(line));
        if (line[0] == '\0' && feof(stdin)) {
            return 0;
        }

        parsed = strtol(line, &end, 10);
        while (end != NULL && (*end == ' ' || *end == '\t' || *end == '\r')) {
            end++;
        }
        if (end != NULL && end != line && *end == '\0') {
            *value = (int)parsed;
            return 1;
        }

        printf("无效的输入，请输入数字：");
    }
}

/* ==================== 链表操作（歌曲列表） ==================== */

/* 创建链表节点 */
ListNode* createListNode(Song song) {
    ListNode* node = (ListNode*)malloc(sizeof(ListNode));
    if (node == NULL) {
        printf("内存分配失败！\n");
        return NULL;
    }

    node->song = song;
    node->next = NULL;
    return node;
}

/* 在链表末尾添加歌曲 */
void addSongToList(ListNode** head, Song song) {
    ListNode* newNode;
    ListNode* current;

    if (head == NULL) {
        return;
    }

    newNode = createListNode(song);
    if (newNode == NULL) {
        return;
    }

    if (*head == NULL) {
        *head = newNode;
    } else {
        current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }

    printf("歌曲 \"%s\" 添加成功！\n", song.name);
}

/* 根据名称查找歌曲 */
ListNode* findSongInList(ListNode* head, const char* name) {
    ListNode* current = head;

    if (name == NULL) {
        return NULL;
    }

    while (current != NULL) {
        if (strcmp(current->song.name, name) == 0) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

/* 根据名称删除歌曲。返回1：删除成功；返回0：删除失败 */
int deleteSongFromList(ListNode** head, const char* name) {
    ListNode* current;
    ListNode* prev;

    if (head == NULL || name == NULL) {
        return 0;
    }
    if (*head == NULL) {
        printf("歌曲列表为空！\n");
        return 0;
    }

    current = *head;
    prev = NULL;

    /* 如果要删除的是头节点 */
    if (strcmp(current->song.name, name) == 0) {
        *head = current->next;
        free(current);
        printf("歌曲 \"%s\" 删除成功！\n", name);
        return 1;
    }

    /* 查找要删除的节点 */
    while (current != NULL && strcmp(current->song.name, name) != 0) {
        prev = current;
        current = current->next;
    }
    if (current == NULL) {
        printf("未找到歌曲 \"%s\"！\n", name);
        return 0;
    }

    prev->next = current->next;
    free(current);
    printf("歌曲 \"%s\" 删除成功！\n", name);
    return 1;
}

/* 显示所有歌曲 */
void displayAllSongs(ListNode* head) {
    int index = 1;
    ListNode* current;

    if (head == NULL) {
        printf("歌曲列表为空！\n");
        return;
    }

    printf("\n========== 歌曲列表 ==========\n");
    printf("%-4s %-30s %-20s %-30s\n", "序号", "歌曲名称", "歌手", "专辑");
    printf("------------------------------------------------------------\n");

    current = head;
    while (current != NULL) {
        printf("%-4d %-30s %-20s %-30s\n",
               index++,
               current->song.name,
               current->song.artist,
               current->song.album);
        current = current->next;
    }
    printf("================================\n\n");
}

/* 修改歌曲信息。返回1：修改成功；返回0：未找到歌曲 */
int modifySongInList(ListNode* head, const char* name) {
    ListNode* node = findSongInList(head, name);
    char newName[MAX_NAME_LEN];
    char newArtist[MAX_ARTIST_LEN];
    char newAlbum[MAX_ALBUM_LEN];

    if (node == NULL) {
        printf("未找到歌曲 \"%s\"！\n", name);
        return 0;
    }

    printf("当前歌曲信息：\n");
    printf("  名称：%s\n", node->song.name);
    printf("  歌手：%s\n", node->song.artist);
    printf("  专辑：%s\n", node->song.album);
    printf("\n请输入新的信息（直接回车保持原值）：\n");

    printf("新名称：");
    readLine(newName, sizeof(newName));
    if (newName[0] != '\0') {
        strcpy(node->song.name, newName);
    }

    printf("新歌手：");
    readLine(newArtist, sizeof(newArtist));
    if (newArtist[0] != '\0') {
        strcpy(node->song.artist, newArtist);
    }

    printf("新专辑：");
    readLine(newAlbum, sizeof(newAlbum));
    if (newAlbum[0] != '\0') {
        strcpy(node->song.album, newAlbum);
    }

    printf("修改成功！\n");
    return 1;
}

/* 按名称排序（冒泡排序，只交换节点中的数据） */
void sortSongsByName(ListNode** head) {
    int swapped;
    ListNode* ptr1;
    ListNode* lptr = NULL;

    if (head == NULL || *head == NULL || (*head)->next == NULL) {
        return;
    }

    do {
        swapped = 0;
        ptr1 = *head;

        while (ptr1->next != lptr) {
            if (strcmp(ptr1->song.name, ptr1->next->song.name) > 0) {
                Song temp = ptr1->song;
                ptr1->song = ptr1->next->song;
                ptr1->next->song = temp;
                swapped = 1;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);

    printf("歌曲列表已按名称排序！\n");
}

/* 获取链表长度 */
int getListLength(ListNode* head) {
    int count = 0;
    ListNode* current = head;

    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

/* 从歌曲列表中随机选择一首歌，链表为空时返回 NULL */
ListNode* getRandomSong(ListNode* head) {
    int length = getListLength(head);
    int index;
    ListNode* current = head;

    if (length <= 0) {
        return NULL;
    }

    index = rand() % length;
    while (index > 0) {
        current = current->next;
        index--;
    }
    return current;
}

/* ==================== 队列操作（播放队列） ==================== */

/* 初始化队列 */
void initQueue(Queue* queue) {
    if (queue == NULL) {
        return;
    }
    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
}

/* 入队（添加歌曲到播放队列） */
void enqueue(Queue* queue, Song song) {
    QueueNode* newNode;

    if (queue == NULL) {
        return;
    }

    newNode = (QueueNode*)malloc(sizeof(QueueNode));
    if (newNode == NULL) {
        printf("内存分配失败！\n");
        return;
    }

    newNode->song = song;
    newNode->next = NULL;

    if (queue->rear == NULL) {
        /* 队列为空，新节点既是队头也是队尾 */
        queue->front = newNode;
        queue->rear = newNode;
    } else {
        /* 队列不为空，将新节点连接到队尾 */
        queue->rear->next = newNode;
        queue->rear = newNode;
    }
    queue->size++;
    printf("歌曲 \"%s\" 已添加到播放队列！\n", song.name);
}

/* 出队（播放下一首）。成功返回 1，队列为空返回 0 */
int dequeue(Queue* queue, Song* song) {
    QueueNode* temp;

    if (queue == NULL) {
        return 0;
    }
    if (queue->front == NULL) {
        printf("播放队列为空！\n");
        return 0;
    }

    temp = queue->front;
    if (song != NULL) {
        *song = temp->song;
    }
    queue->front = temp->next;
    if (queue->front == NULL) {
        queue->rear = NULL;
    }

    free(temp);
    queue->size--;
    return 1;
}

/* 显示播放队列 */
void displayQueue(Queue* queue) {
    int index = 1;
    QueueNode* current;

    if (queue == NULL || queue->front == NULL) {
        printf("播放队列为空！\n");
        return;
    }

    printf("\n========== 播放队列 ==========\n");
    printf("%-4s %-30s %-20s %-30s\n", "序号", "歌曲名称", "歌手", "专辑");
    printf("------------------------------------------------------------\n");

    current = queue->front;
    while (current != NULL) {
        printf("%-4d %-30s %-20s %-30s\n",
               index++,
               current->song.name,
               current->song.artist,
               current->song.album);
        current = current->next;
    }
    printf("================================\n");
    printf("队列中共有 %d 首歌曲\n\n", queue->size);
}

/* 清空队列 */
void clearQueue(Queue* queue) {
    QueueNode* temp;

    if (queue == NULL) {
        return;
    }

    while (queue->front != NULL) {
        temp = queue->front;
        queue->front = queue->front->next;
        free(temp);
    }
    queue->rear = NULL;
    queue->size = 0;
}

/* 使用 Fisher-Yates 算法随机打乱播放队列 */
void shuffleQueue(Queue* queue) {
    int size;
    int i;
    int j;
    Song* songs;
    Song temp;
    QueueNode* current;

    if (queue == NULL) {
        return;
    }
    if (queue->front == NULL || queue->size <= 1) {
        printf("播放队列为空或只有一首歌曲，无需打乱！\n");
        return;
    }

    size = queue->size;
    songs = (Song*)malloc((size_t)size * sizeof(Song));
    if (songs == NULL) {
        printf("内存分配失败！\n");
        return;
    }

    /* 将队列中的歌曲复制到数组 */
    current = queue->front;
    for (i = 0; i < size && current != NULL; i++) {
        songs[i] = current->song;
        current = current->next;
    }

    /* Fisher-Yates 洗牌 */
    for (i = size - 1; i > 0; i--) {
        j = rand() % (i + 1);
        temp = songs[i];
        songs[i] = songs[j];
        songs[j] = temp;
    }

    /* 将打乱后的歌曲写回队列节点 */
    current = queue->front;
    for (i = 0; i < size && current != NULL; i++) {
        current->song = songs[i];
        current = current->next;
    }

    free(songs);
    printf("播放队列已随机打乱！\n");
}

/* ==================== 栈操作（播放历史） ==================== */

/* 初始化栈 */
void initStack(Stack* stack) {
    if (stack == NULL) {
        return;
    }
    stack->top = NULL;
    stack->size = 0;
}

/* 入栈（记录播放历史） */
void push(Stack* stack, Song song) {
    StackNode* newNode;

    if (stack == NULL) {
        return;
    }

    newNode = (StackNode*)malloc(sizeof(StackNode));
    if (newNode == NULL) {
        printf("内存分配失败！\n");
        return;
    }

    newNode->song = song;
    newNode->next = stack->top;
    stack->top = newNode;
    stack->size++;
}

/* 出栈（查看最近播放）。成功返回 1，栈为空返回 0 */
int pop(Stack* stack, Song* song) {
    StackNode* temp;

    if (stack == NULL) {
        return 0;
    }
    if (stack->top == NULL) {
        printf("播放历史为空！\n");
        return 0;
    }

    temp = stack->top;
    if (song != NULL) {
        *song = temp->song;
    }
    stack->top = temp->next;
    free(temp);
    stack->size--;
    return 1;
}

/* 显示播放历史（不删除元素） */
void displayStack(Stack* stack) {
    int index = 1;
    StackNode* current;

    if (stack == NULL || stack->top == NULL) {
        printf("播放历史为空！\n");
        return;
    }

    printf("\n========== 播放历史 ==========\n");
    printf("%-4s %-30s %-20s %-30s\n", "序号", "歌曲名称", "歌手", "专辑");
    printf("------------------------------------------------------------\n");

    current = stack->top;
    while (current != NULL) {
        printf("%-4d %-30s %-20s %-30s\n",
               index++,
               current->song.name,
               current->song.artist,
               current->song.album);
        current = current->next;
    }
    printf("================================\n");
    printf("历史记录中共有 %d 首歌曲\n\n", stack->size);
}

/* 清空栈 */
void clearStack(Stack* stack) {
    StackNode* temp;

    if (stack == NULL) {
        return;
    }

    while (stack->top != NULL) {
        temp = stack->top;
        stack->top = stack->top->next;
        free(temp);
    }
    stack->size = 0;
}

/* ==================== 辅助功能 ==================== */

/* 输入歌曲信息 */
Song inputSong(void) {
    Song song;

    printf("请输入歌曲名称：");
    readLine(song.name, sizeof(song.name));

    printf("请输入歌手：");
    readLine(song.artist, sizeof(song.artist));

    printf("请输入专辑：");
    readLine(song.album, sizeof(song.album));

    return song;
}

/* 释放歌曲链表 */
static void freeSongList(ListNode** head) {
    ListNode* current;
    ListNode* temp;

    if (head == NULL) {
        return;
    }

    current = *head;
    while (current != NULL) {
        temp = current;
        current = current->next;
        free(temp);
    }
    *head = NULL;
}

/* ==================== 菜单函数 ==================== */

/* 主菜单 */
void showMainMenu(void) {
    printf("\n========== 音乐播放器 ==========\n");
    printf("1. 歌曲管理\n");
    printf("2. 播放队列管理\n");
    printf("3. 播放历史查看\n");
    printf("4. 播放歌曲（从队列中播放）\n");
    printf("5. 随机播放（从歌曲列表中随机选择）\n");
    printf("0. 退出程序\n");
    printf("================================\n");
    printf("请选择操作：");
}

/* 歌曲管理子菜单 */
void showSongMenu(void) {
    printf("\n========== 歌曲管理 ==========\n");
    printf("1. 添加歌曲\n");
    printf("2. 删除歌曲\n");
    printf("3. 修改歌曲\n");
    printf("4. 查询歌曲\n");
    printf("5. 显示所有歌曲\n");
    printf("6. 按名称排序\n");
    printf("0. 返回主菜单\n");
    printf("================================\n");
    printf("请选择操作：");
}

/* 播放队列管理子菜单 */
void showQueueMenu(void) {
    printf("\n========== 播放队列管理 ==========\n");
    printf("1. 添加歌曲到播放队列\n");
    printf("2. 显示播放队列\n");
    printf("3. 清空播放队列\n");
    printf("4. 随机打乱播放队列\n");
    printf("0. 返回主菜单\n");
    printf("================================\n");
    printf("请选择操作：");
}

/* ==================== 主程序 ==================== */

int main(void) {
    ListNode* songList = NULL;   /* 歌曲列表（链表） */
    Queue playQueue;             /* 播放队列 */
    Stack playHistory;           /* 播放历史 */
    int choice = 0;
    int subChoice = 0;
    int running = 1;
    char name[MAX_NAME_LEN];
    Song song;

    initQueue(&playQueue);
    initStack(&playHistory);
    srand((unsigned int)time(NULL));   /* 初始化随机数种子 */

    printf("欢迎使用音乐播放器！\n");

    while (running) {
        showMainMenu();
        if (!readInt(&choice)) {
            printf("\n输入结束，程序退出。\n");
            break;
        }

        switch (choice) {
        case 1:   /* 歌曲管理 */
            while (1) {
                showSongMenu();
                if (!readInt(&subChoice)) {
                    printf("\n输入结束，程序退出。\n");
                    running = 0;
                    break;
                }

                switch (subChoice) {
                case 1:   /* 添加歌曲 */
                    song = inputSong();
                    addSongToList(&songList, song);
                    break;
                case 2:   /* 删除歌曲 */
                    printf("请输入要删除的歌曲名称：");
                    readLine(name, sizeof(name));
                    deleteSongFromList(&songList, name);
                    break;
                case 3:   /* 修改歌曲 */
                    printf("请输入要修改的歌曲名称：");
                    readLine(name, sizeof(name));
                    modifySongInList(songList, name);
                    break;
                case 4: { /* 查询歌曲 */
                    ListNode* found;
                    printf("请输入要查询的歌曲名称：");
                    readLine(name, sizeof(name));
                    found = findSongInList(songList, name);
                    if (found != NULL) {
                        printf("\n找到歌曲：\n");
                        printf("  名称：%s\n", found->song.name);
                        printf("  歌手：%s\n", found->song.artist);
                        printf("  专辑：%s\n", found->song.album);
                    } else {
                        printf("未找到歌曲 \"%s\"！\n", name);
                    }
                    break;
                }
                case 5:   /* 显示所有歌曲 */
                    displayAllSongs(songList);
                    break;
                case 6:   /* 按名称排序 */
                    sortSongsByName(&songList);
                    break;
                case 0:   /* 返回主菜单 */
                    goto song_menu_done;
                default:
                    printf("无效的选择，请重新输入！\n");
                }
            }
        song_menu_done:
            break;

        case 2:   /* 播放队列管理 */
            while (1) {
                showQueueMenu();
                if (!readInt(&subChoice)) {
                    printf("\n输入结束，程序退出。\n");
                    running = 0;
                    break;
                }

                switch (subChoice) {
                case 1: { /* 添加歌曲到播放队列 */
                    ListNode* found;
                    printf("请输入要添加到播放队列的歌曲名称：");
                    readLine(name, sizeof(name));
                    found = findSongInList(songList, name);
                    if (found != NULL) {
                        enqueue(&playQueue, found->song);
                    } else {
                        printf("未找到歌曲 \"%s\"！请先在歌曲管理中添加该歌曲。\n", name);
                    }
                    break;
                }
                case 2:   /* 显示播放队列 */
                    displayQueue(&playQueue);
                    break;
                case 3:   /* 清空播放队列 */
                    clearQueue(&playQueue);
                    printf("播放队列已清空！\n");
                    break;
                case 4:   /* 随机打乱播放队列 */
                    shuffleQueue(&playQueue);
                    break;
                case 0:   /* 返回主菜单 */
                    goto queue_menu_done;
                default:
                    printf("无效的选择，请重新输入！\n");
                }
            }
        queue_menu_done:
            break;

        case 3:   /* 播放历史查看 */
            displayStack(&playHistory);
            break;

        case 4:   /* 播放歌曲（从队列中播放） */
            if (dequeue(&playQueue, &song)) {
                printf("\n正在播放：\n");
                printf("  名称：%s\n", song.name);
                printf("  歌手：%s\n", song.artist);
                printf("  专辑：%s\n", song.album);
                printf("播放完成！\n");
                push(&playHistory, song);   /* 将播放的歌曲加入历史记录 */
            }
            break;

        case 5: { /* 随机播放（从歌曲列表中随机选择） */
            ListNode* randomSong = getRandomSong(songList);
            if (randomSong == NULL) {
                printf("歌曲列表为空，无法随机播放！\n");
            } else {
                song = randomSong->song;
                printf("\n正在播放：\n");
                printf("  名称：%s\n", song.name);
                printf("  歌手：%s\n", song.artist);
                printf("  专辑：%s\n", song.album);
                printf("播放完成！\n");
                push(&playHistory, song);
            }
            break;
        }

        case 0:   /* 退出程序 */
            printf("感谢使用，再见！\n");
            running = 0;
            break;

        default:
            printf("无效的选择，请重新输入！\n");
        }
    }

    /* 释放所有动态内存 */
    freeSongList(&songList);
    clearQueue(&playQueue);
    clearStack(&playHistory);

    return 0;
}
