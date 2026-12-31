# 接手说明

用中文和用户交流。目标、进度、命令见 `README.md`；这里只写接着做需要知道的事。

## 范围

- 只做 1996 年的 `KIZUATO.EXE`（`E:\Games\Leaf\KIZUATO\KIZUATO.org` 是原版；同目录的 `KIZUATO.EXE` 被 kzhook 改过，不要用）。
- 不要看、不要检查 CG 图片；只写加载图片的代码，图片由用户自己测试。
- 不要提交游戏文件、编译器或从中取出的数据（剧本、图片、音乐）。
- 写法经验先读 `lvns1-decomp/CLAUDE.md` 和 `lvns3-decomp/match/README.md`，这里只记痕特有的部分。

## 本机环境

- Python：`C:\Users\76019\AppData\Local\Python\bin\python.exe`（已装 capstone、pefile）。PATH 里靠前的 `python` 是商店占位程序，不能用。
- 编译器：`E:\GitHub\lvns1-decomp\MSVC400`。
- `SIZUKU.EXE` 原版：`E:\Games\Leaf\SIZUKU\SIZUKU.org`。

每次提交前跑一次不带参数的 `match.py`，已匹配的数量不能减少；再更新 README 的进度表。

## 痕和雫的差别（已确认的）

- **存档区 `g_state` 在 `0x41A580`，4206 字节**（雫是 4180）。成员相同但顺序不同，见 `match/state.h`。
  两份副本在 `0x41C670`（`g_save_a` 指向）和 `0x41B5F0`（`g_save_b` 指向）。校验和在 `+0x3A`，密钥在最后一个字节，算法不变。
  存档前 32 字节在写盘前填随机数（`save_encode` 开头多了一个循环）。
- 没有 `chr_count` / `chr_list[8]`，也没有 `chr_load` / `chr_free` / `chr_draw`：痕不缓存立绘，
  `chr_show(pos, no)`（`0x402B40`）每次直接读 `C%02x.LFG` 画到后台缓冲。
  多出来的三个字节 `old_r/old_c/old_l`（`0x41A5A5`）其实是**每个位置的层次（0–2，0xFF = 空）**，名字还没改；
  `chr_order`（`0x402C10`）把层次压紧，`state_return` 按层次 0→2 的顺序重画。
  清人物时两组一起清：`chr_r = chr_c = chr_l = 0xFF; old_r = old_c = old_l = 0xFF;`
- 标志从 90 个变成 128 个（`flags[128]`，`0x41A5BC`）。脚本里对 `flags[n]` 的下标要逐个重新核对，不能照搬雫的。
- **调色板 32 色**：`AnimatePalette(g_hpal, 0, 32, …)`。清屏的填充值是 `0x10`（内联汇编里 `mov eax, 0x10101010`），雫是 0。
- 存档文件名 `MAX2_%02d.SAV`，封包 `MAX2DATA.PAK`。
- `pal_mix_nopresent` 在痕里没有单独的一份，`0x413000` 是 `pal_mix`。
- `cd_stop2`（`0x40A810`）在痕里是真函数：用 `auxSetVolume` 分 32 步把音量降到 0 再停。
- `scene_clear` 先看 `g_pal_shown`，决定用 `pal_fade_out(1)` 还是 `fade_out(1)`；`fade_out` 多了一个参数。
- `scene_clear_a` / `scene_clear_b` / `scene_clear_now`（`0x410990` / `0x4109F0` / `0x410EC0`）：`g_state.a57` 为 0 时清缓冲，否则用 16 号色填满。
- 过场编号从 13 种变成 20 种（`trans_in` / `trans_out` 的 switch），新增的都写完了：
  `iris.c`（13）、`wipe.c`（14–17）、`cross.c`（`in_18`）、`lines.c`（19）。它们用 `trig.c` 的 `sin_half` / `cos_half`（角度单位是半度）。
- **`g_window_w` / `g_window_h` 是 `volatile`**（每次用都重新读），`g_view_w` / `g_view_h` 不是。用到窗口大小的函数都要这样声明。
- `menu_run` 有 7 个参数（雫是 6 个）；`slot_menu`（`0x40B0A0`）是痕新写的存档槽选择，写法接近 `lvns3-decomp/match/slotmenu.c`。
- 新增的特效：`claw_1` / `blood` / `claw_2`（`claw.c`、`claw2.c`）；`quake` 会先放 3 号音效，结束后换回原来的。
- CD 和音效各有一个信号量（`g_cd_sem` `0x41D9A8`、`g_se_sem` `0x41D960`），调用 `cd_*` / `se_*` 的地方都包着
  `WaitForSingleObject` / `ReleaseSemaphore`；CD 的还要 `g_cd_thread++` / `--`（`0x41D872`）。
- `pal_dim_in`、`fade_out` 多了一个参数（传给 `pal_fade_in` / `pal_fade_out`）；`event.c` 等还没搬的文件里的调用要跟着改。
- 存档多了时间戳（`+166..+172`，`GetLocalTime`）和 `+174` 的有效标记；`save_info`（`0x40DCD0`）读它。
  `save_encode` 开头先往前 32 字节填随机数。
- 标志下标：已读剧本位 `flags[40 + (no >> 3)]`，V 图 `flags[70 + …]`，H 图 `flags[80 + …]`，`flags[101]`、`flags[102]` 另有用途。
- `fx_406CA0(no, 0)`（`bgpal.c`）：`cg_load` / `vis_load` / `state_return` 在 `flags[102]` 或 `a57` 非 0 时调用。
- 文件名：`%03d.SCN`、`V%02d.LFG`、`H%02d.LFG`、`S%02d.LFG`、`C%02x.LFG`、`KZ_VD%02d.P16`。
- `trans_lines` 里雫那个没初始化指针的 bug 在痕里修了（`dst2 = dst + 399 * 640`），步长也从 8 行变成 2 行。
- `lfg_decode` 从 `0x4075F0` 开始；`asm.py` 把 `0x407640` 误认成了函数头。
- 过场函数里，雫用下标的循环有些在痕里改成了指针（`trans_a`：`for (p = g_dither; p < g_dither + 16; p++)` 一类）。

- 开场：`opening_movie`（`0x404780`，`opmovie.c`）调用 `opening_clouds`（`0x404EA0`）三次，参数为 1 的那次最后进标题画面。
  标题图是 `TITLE.LFG`、`TITLE2.LFG`、`TITLE2_.LFG`；`OP*W.SDT` 解压后由 `slide_in` / `overlay_or` 画出来。
- 波纹字幕 `text_show_a` / `text_show_b`（`wavetext.c`）：雫的三个函数在痕里合成两个，参数是 `(id, in, out)`。
  `in` / `out`：0 = 直接，1 = 调色板渐变，2 = 波幅渐变。a 是左右摆，b 是上下摆。

## 剧本的文字命令（已确认）

- **`0x401000` 就是 `script_run`**（文字解释器，`msgrun.c`）。命令是二进制字节，和 To Heart（`lvns3-decomp/match/msgrun.c`）同一套，
  不是雫的 ASCII 字母：`0xAF` 结束；小于 `0x20` 的字节和下一个字节合成字模号（`0x1FFF` 是空格）；`0x20` 以上是命令。
- 走同一段文字的还有 `msg_redraw`（`0x402080`）、`text_redraw`（`0x402420`）、`log_view`，跳过参数的长度要和 `script_run` 一致。
- 等待图标的字模号是 `0xDF`（等按键）和 `0xE2`（翻页）。菜单项开头可以带 `0xB9`（横坐标 / 8）和 `0xBA`（纵坐标，低字节在前）。
- `flags[100]` 是换画面时要放的 CD 曲号；`0x40AC50` / `0x40AC60` 是空函数（`se_nop_a` / `se_nop_b`）。

## 写法上踩过的坑

- `switch` 里什么都不做的命令，写空的 `break` 会和 `default` 合并；写 `i = 0;` 才会在跳转表里各占一项（见 `redraw.c`）。
- 对变量取地址（`LOW(c)`）会让它留在栈上。`switch` 里用 `(BYTE)c`。
- `g_wave` 在 `sefade.c` 里要声明成 `volatile`，否则会提前读。
- `SCALE_X` / `SCALE_Y` 对不上时试 `g_window_w * x / g_view_w`（乘数写在前面），见 `menu_run`。
- `hunt.py` 按 `-j 4` 开进程，几个一起跑会很慢；长函数用 `climb.py`（单进程、多线程），`-n 1` 是每种写法单独编译。

- **改了文件里的声明（加减 `// SYMBOL`、原型、`extern`）之后，同文件里靠 `ctx_*` 占位对上的函数可能掉回 9x%**
  （`scn_free`、`trans_in` 都掉过）。改完跑一次全量 `match.py`，掉了的用 `vary.py --ctx 40 文件 函数` 重新定。
- `opening_clouds` 必须单独成文件，而且要留着没用到的 `hi` / `lo` 两个局部变量，否则调色板下标的 `ecx` / `esi` 会对调。
- `f(mem_lock(h), "…")` 会先压字符串再调用 `mem_lock`；原版多半是先存进局部变量（`p = mem_lock(h);`）。
- 循环计数器清零的位置（`x = 0;` 写在哪一句后面）影响寄存器分配和 `xor` 的位置，对不上时逐个位置试。
- `vary.py` 匹配后会把选中的写法写回文件；没匹配时 `@{…@}` 留在文件里，用 `tools/strip.py match/*.c` 还原成第一种。
- `hunt.py` 在部分文件上会崩（`min() iterable argument is empty`），换 `vary.py`。
- 比较指令操作数顺序反了（`cmp bl, mem` / `cmp mem, bl`）：先试交换 `==` 两边，再试 `--ctx`。
- 偏移量先存进局部变量再加，才会出 `lea eax, [ecx + eax]`（见 `trans_a`、`trans_a_half`）。
- **番外編（`saorin-decomp/lvnsx`，已全部匹配）的源码离痕最近**：换上痕的名字和 CD / SE 信号量的宏，多数函数直接就对上。对不上时先看它。
- 编译器会删掉的代码也影响寄存器分配：`save_read` 里 `if (size == 4206)` 内又判断了一次 `if (size != 4206)`。
- 只差寄存器或读取顺序时，编译器是按符号和临时变量的编号（模 32）取舍的，用 `tools/pads.py` 搜：
  `#include <windows.h>` 之前的未用声明影响 Windows 函数的编号，它和 `match.h` 之间的影响 `g_hwnd` 一类。
  `switch (0) { case 0: ; }` 不出代码，但多占一个临时变量（见 `window_proc.c`）。`extern` 的先后会决定 `cmp` 的操作数顺序。
- 没用到的局部变量按大小起作用：`cd_wait` 要留着 `char unused[16]`。
- 被调函数原型里参数的符号也影响调用处：`slot_draw` 要把 `script_run` 声明成 `(…, WORD col, short shadow, …)`。
- 循环里重复的子式先存进变量才对：`pal_fade_to` 的 `k = g_fade_steps - i;` 写在 `t = tick_now();` 之后。
- `pads.py`、`hunt.py` 的输出只含目标函数，直接覆盖会丢掉同文件的其他函数：先拆成单独的文件。

## 现状

游戏代码区已全部对上，205 个函数的源码都在 `match/` 里（见 README 的进度表）。开头注明 `Shared with To Heart` 的文件来自 `lvns3-decomp`，已换成痕的名字。`0x40C010` 确认是 `event_run`（事件剧本解释器，`event.c`），
`0x40EC70` 是 `window_proc`，`0x4085B0` 是 `game_main`，在 `game_thread`（`0x40E880`）里跑。

- `asm.py --todo` 还会列出 9 段（`0x402D10`、`0x407640`、`0x40B970`、`0x4114E0`、`0x4122F0`–`0x412800`），
  都是跳转表或函数中间被误认成的函数头，不是漏掉的函数。
- `// ?FUNCTION`（11 个）是痕里没有的《雫》函数；`// ?SYMBOL` 只出现在已匹配函数用不到的声明上。
- 能做的后续：给还叫 `fx_406CA0`、`old_r` 一类的名字定名；把 `match/` 连成能运行的程序。
