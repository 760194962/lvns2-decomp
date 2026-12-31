# lvns2-decomp

A byte-matching decompilation of `KIZUATO.EXE`, the engine of **Kizuato** (痕 -きずあと-), Leaf's 1996 visual novel
for Windows, in C for Visual C++ 4.0.

- **Status:** all game code is matched: 205 functions, 73,227 bytes, all of them in `match/`.
- **Not a port:** each function is compiled and compared on its own. The sources have not been linked into a working program yet.
- **Porting or reimplementing is welcome.** Unused declarations (`ctx_*`, `zp*`, `zq*`), `switch (0)` blocks and similar oddities are
  only there to reproduce the original register allocation and can be dropped. Names are guesses, not the original authors'.
- **Not included:** game files and the compiler. You need your own copy of both.
- **License:** [Unlicense](LICENSE) (public domain): do anything you like with it, no attribution needed. It covers only what the
  author of this repository can license; the original game and its engine remain the property of their rights holders.
- Related: [lvns1-decomp](https://github.com/760194962/lvns1-decomp) (Shizuku / 雫) and
  [lvns3-decomp](https://github.com/760194962/lvns3-decomp) (To Heart).

The rest of this document is in Chinese.

---

《痕 -きずあと-》（Leaf）1996 年 Windows 版 `KIZUATO.EXE` 的逐字节匹配反编译，做法与 `lvns1-decomp`（《雫》）相同。
目标是还原引擎源码，不是移植。2009 年重制版同捆的「痕Origin」不在范围内。

仓库里没有游戏文件，也没有编译器，需要自备：

| | |
|---|---|
| `KIZUATO.EXE` | 113,152 字节，SHA-1 `b82d07d70b29a620a6223287ddbb0d9032ca5cc3`（链接于 1996-07-18） |
| 编译器 | Visual C++ 4.0（链接器 3.0），选项 `/O2 /Gy`，与《雫》相同 |

## 进度

| | 函数 | 字节 |
|---|---|---|
| 游戏代码合计（`0x4133C0` 起是 C 运行库） | 205 | 73,227 |
| `match/` 里已匹配 | 205 | 73,227 |
| 尚未匹配 | 0 | 0 |

`match/` 盖住了整个游戏代码区（`0x401000`–`0x4133C0`），剩下的字节都是 `0xCC` 填充。
`match/` 里还有 11 个标着 `// ?FUNCTION` 的是《雫》有、痕里没有的函数，只作对照。

「匹配」指机器码相同，并且每个调用目标和全局变量地址都正确。

## 用法

```
pip install capstone pefile
python tools/match.py --vc <MSVC400> --exe KIZUATO.EXE                     # 全部重新编译并比较
python tools/match.py --vc <MSVC400> --exe KIZUATO.EXE -d 函数 match/x.c   # 看某个函数的差异
python tools/asm.py   --exe KIZUATO.EXE --todo                             # 还没写的函数
python tools/asm.py   --exe KIZUATO.EXE 40CF30                             # 带名字的反汇编
python tools/xref.py  --exe KIZUATO.EXE 41A580 41A650                      # 谁访问了这段地址
python tools/vary.py / hunt.py / spread.py                                 # 同 lvns1-decomp
python tools/climb.py --vc <MSVC400> --exe KIZUATO.EXE match/x.c 函数 -o best.c   # 长函数、或机器忙时代替 hunt.py
python tools/pads.py  --vc <MSVC400> --exe KIZUATO.EXE match/x.c 函数 -o best.c   # 只差寄存器或读取顺序时，搜未用声明的个数；输出只含这一个函数
python tools/moveout.py match/x.c 函数 best.c                              # hunt.py 对上后，把函数拆成单独的文件
python tools/strip.py match/*.c                                            # vary.py 没对上时，把残留的 @{…@} 还原成第一种写法
```

与《雫》对照用的两个工具（需要 `SIZUKU.EXE` 和 `lvns1-decomp`）：

```
python tools/pair.py --exe KIZUATO.EXE --sizuku SIZUKU.EXE --lvns1 <lvns1-decomp> > symbols/pair.txt
python tools/port.py --exe KIZUATO.EXE --sizuku SIZUKU.EXE --lvns1 <lvns1-decomp>   # 重新生成 symbols/addrmap.txt
```

`port.py --write` 会用《雫》的源码覆盖 `match/`，只在建仓时用过一次，**不要再用**。

`tools/shared.py --lvns3 <lvns3-decomp>` 核对与 To Heart 共用的函数，结果在 `symbols/shared-with-lvns3.txt`。

## 目录

- `match/`：C 源码。`// FUNCTION 0x地址` 标在函数前，`// SYMBOL 0x地址 名字` 声明外部符号；
  `// ?FUNCTION`、`// ?SYMBOL` 后面还是《雫》的地址，表示在痕里的地址没定下来。
- `symbols/pair.txt`：痕的每个函数在《雫》里最像的函数和相似度。
- `symbols/addrmap.txt`：《雫》地址 → 痕地址，由成对函数逐条指令对齐得出；带 `?` 的有歧义。`manual.txt` 是手工定的。
- `symbols/functions.csv`、`globals.csv`、`crt.txt`：名字。沿用《雫》的，是推测的，不是原作者的。
- `CLAUDE.md`：接手说明。

## 许可证

[Unlicense](LICENSE)：放弃版权，归入公有领域，可以随意使用、修改、再发布和商用，不需要署名。
只覆盖本仓库作者有权授权的部分；原版游戏和引擎的权利仍属于原权利人。
