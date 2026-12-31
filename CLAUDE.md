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
- `vary.py` 匹配后会把选中的写法写回文件；没匹配时 `@{…@}` 留在文件里，用 `tools/strip.py match/*.c` 还原成第一种。
- `hunt.py` 在部分文件上会崩（`min() iterable argument is empty`），换 `vary.py`。
- 比较指令操作数顺序反了（`cmp bl, mem` / `cmp mem, bl`）：先试交换 `==` 两边，再试 `--ctx`。
- 偏移量先存进局部变量再加，才会出 `lea eax, [ecx + eax]`（见 `trans_a`、`trans_a_half`）。

## 下一步（按收益排）

1. `script_run`（4216 字节，95%）：长度和指令都对，只差 `esi` / `edi` 整体对调（原版 `p` 在 `esi`，`top` 和 `v` 在 `edi`）。
   声明的顺序和个数、初始化语句的顺序、单独替换各段里的变量名都试过，翻不过来。
   已知删掉 `0xBD`–`0xC0` 段或 `0xC5` / `0xC6` 段就会翻转；把 `0xC5` 段的变量改成块内声明（To Heart 就是这样写的）也会翻转，
   但多数写法会让 `ReleaseSemaphore` 的地址进 `ebp`。应当从这两段的变量归属接着找。
2. 差一点的：`slot_menu`（99%，鼠标坐标 `cmp` 的操作数顺序，纵坐标判断里 `ecx` / `ebp` 对调）、
   `quake`（97%，`x` 的存放时机和末尾 `g_se_sem` 的读取位置）、`cd_wait`（93%，`mciSendCommand` 和 `g_cd_dev` 的读取顺序）、
   `slot_draw`（92%，`y + 56` 和名字指针的寄存器对调）、`pal_fade_to`（88%）、
   `save_read`（64%，原版循环计数器单独用 `di`，且和 0 比较时没有借用 `bx`）。
3. 从《雫》搬来还差很多的：`msg_overlay_step`、`pak_load`、`lfg_decode`、`WinMain`。
4. `// ?SYMBOL` / `// ?FUNCTION`（21 个）：先在 `symbols/addrmap.txt` 里找带 `?` 的候选，再用 `xref.py` 确认。
5. 还没有源码的：`text_show_a`（`0x405E60`）、`text_show_b`（`0x405910`，都由 `msg_command` 调用）、`0x404780`、`0x404EA0`、
   `0x4085B0`、`0x40EC70`（4543 字节）。`0x40C010`（3564 字节）标成 `scn_vars_init` 是按调用关系猜的，没有核实。
   `asm.py --todo` 列出 21 段（有几段是跳转表被误认成的函数头，`0x4122F0`–`0x412800` 是格式化函数的片段）。
