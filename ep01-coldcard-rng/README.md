# 第 1 集：差一個字，1,789 顆比特幣不見了

影片：https://youtu.be/phWZ1Pqa564

不用相信我，自己跑一次。這裡只有玩具實驗，不含任何真實裝置的參數，也不能用來攻擊錢包。

## 準備

需要 `gcc`、Python 3、`numpy`、`scipy`。

```sh
pip install numpy scipy
gcc -O3 toy.c -o toy
```

## 實驗

| 影片裡的說法 | 指令 | 我的結果 |
|---|---|---|
| 同一個起點，結果完全一樣 | `./toy show 12345`，跑兩次 | 兩次都是 `bf42e5c8…4a641770` |
| 統計檢驗分不出真假 | `python3 stats.py` | 亂度 7.999994 對 7.999995（滿分 8） |
| 「至少 5 種不同數字」的檢查擋不住 | `python3 stats.py` | 一百萬組全部通過 |
| hash 不會讓起點變多 | `python3 stats.py` | 65,536 進，65,536 出 |
| 只問「有沒有定義」，擋不住 | `gcc guard.c` | 編譯成功 |
| 改問「數值是多少」，才擋得住 | `gcc -DSTRICT guard.c` | 編譯失敗，這就是要的結果 |
| 43 億種起點，39 秒試完 | `./toy crack 32 4294967295` | DGX Spark 單核心 38.9 秒，你的電腦可能較慢 |

真亂數每次都不同，所以你的 `real` 那一行會和我的有小差異。

## 自己讀原始碼（4.0.1 版實際使用的版本）

- 錢包本體：[Coldcard/firmware](https://github.com/Coldcard/firmware)，tag `2021-03-29T1927-v4.0.1`
  - `shared/seed.py` 第 348 到 361 行：產生錢包
  - `stm32/COLDCARD/mpconfigboard.h` 第 77 行：開關設為 0
  - `stm32/COLDCARD/rng.c` 第 61 行：自己寫的硬體亂數
- 密碼學程式庫：[switck/libngu](https://github.com/switck/libngu)，commit `74b373c2`，`ngu/random.c` 第 22 到 31 行
- 底層系統：[Coldcard/micropython](https://github.com/Coldcard/micropython)，commit `4db3518e`，`ports/stm32/rng.c` 第 64 到 100 行
- 換程式庫的那筆修改：firmware commit `b18723dd`
- 第一筆修正：firmware commit `ca724637`

## 如果你有 Coldcard

只更新韌體，救不了已經產生的種子。請照[原廠的安全公告](https://coldcard.com/security/)處理。
