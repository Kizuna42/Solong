# So_long - 42 School Project

「Lantern Keep」では、ランタンを灯した番人を動かして 3 つの結晶を集めます。最後の結晶を拾うと、鍵のかかった扉が緑の矢印に変わります。

![石壁の迷路に番人、3つの結晶と鍵のかかった扉があり、下部に歩数と残りの個数が見える](docs/lantern.png)

ビルド後は `./so_long map/lantern.ber` でこのマップを遊べます。

## 🎮 ゲーム概要

- **目標**: マップ上のすべての収集アイテム（C）を集め、出口（E）から脱出
- **操作**: WASD または矢印キーでプレイヤー（P）を移動
- **終了**: ESC キーまたはウィンドウの × ボタン
- **移動カウンター**: 下部に歩数と残りの結晶数を表示。ターミナルにも出口までの歩数を表示し、壁や閉じた扉への入力は数えません。

## 🛠️ 技術仕様

- **言語**: C
- **グラフィックライブラリ**: MiniLibX (Linux 版)
- **コンパイル**: 42 Norm 準拠、`-Wall -Wextra -Werror`
- **メモリ管理**: 終了時にマップと MiniLibX の画像・ウィンドウを解放
- **ファイル読み込み**: `read` で最後まで読み込み、読み込みの失敗と NUL バイトはエラーにする

## 📋 要件

### Linux 環境

```bash
# 必要なパッケージをインストール
sudo apt-get update
sudo apt-get install gcc make xorg libx11-dev libxext-dev libbsd-dev
```

### MiniLibX の取得

`minilibx-linux/` はリポジトリに含まれていない（`.gitignore` 対象）ため、ビルド前にリポジトリ直下へ配置する。

```bash
git clone https://github.com/42Paris/minilibx-linux.git minilibx-linux
git -C minilibx-linux switch --detach f07d00f07c5c652223f505b526f84dab73cf2598
```

CI と同じ版を使うと、[ウィンドウのサイズ指定を初期化する修正](https://github.com/42Paris/minilibx-linux/commit/a0ce07ba22460ee66e62b6c56d60b33946aeb13d)が入る。すでに取得済みなら、作業中の変更がないことを確認し、`git -C minilibx-linux fetch origin` の後に上の `switch` と `make` を実行する。

## 🚀 コンパイル・実行

```bash
# コンパイル
make

# プロジェクト直下から起動
./so_long map/lantern.ber

# 最短 4 歩の練習用マップ
./so_long map/map_minimal.ber

# クリーンアップ
make clean    # オブジェクトファイル削除
make fclean   # 実行ファイルも削除
make re       # 再コンパイル
```

## 🗺️ マップ形式

### 有効な文字

- `1`: 壁
- `0`: 空きスペース
- `P`: プレイヤー開始位置（1 つのみ）
- `E`: 出口（1 つのみ）
- `C`: 収集アイテム（1 つ以上）

### マップ要件

- `.ber`拡張子
- 長方形形状
- 壁で完全に囲まれている
- 有効なパスが存在する

## 📁 プロジェクト構造

```
Solong/
├── src/                 # ソースファイル
│   ├── map.c           # マップ読み込み
│   ├── map_checker.c   # マップ形式の検証
│   ├── flood_fill.c    # 到達可能性判定
│   ├── render.c        # 描画処理
│   ├── render_mouv.c   # 移動処理
│   ├── texture.c       # main・キー処理
│   ├── cleanup.c       # リソース解放・終了処理
│   └── ...
├── includes/           # ヘッダファイル
├── libft/             # 42ライブラリ（get_next_line を含む）
├── minilibx-linux/    # MiniLibX Linux版（別途取得、git 管理外）
├── textures/          # ゲーム画像
├── map/              # テストマップ
├── tests/            # テストスクリプト
└── Makefile
```

## 🧪 テスト

```bash
make
./tests/run_tests.sh              # 不正マップがエラー終了するか、有効マップで起動するかを確認
VALGRIND=1 ./tests/run_tests.sh   # エラー系ケースを valgrind でリークチェック
bash tests/fault_injection.sh     # 確保・読み込みの失敗を 1 回ずつ起こし、異常終了・誤った受理・解放漏れがないかを検査
bash tests/play.sh                # 仮想画面で移動・終了を確認（xvfb、xauth、xdotool が必要）
bash tests/window_memory.sh       # ウィンドウの起動から Esc 終了までを検査（さらに x11-utils、valgrind が必要）
```

- `window_memory.sh` は実際にウィンドウを開き、キー入力を受け付けてから Esc を送る。未初期化の値の使用、不正なメモリアクセス、確実なリークと間接リークを失敗として扱う
- 不正なマップでは `Error` で始まるメッセージを標準エラーに出力し、終了コード 1 で終了する
- 有効マップの起動確認は `DISPLAY` があるか `xvfb-run` が使える環境でのみ実行される
- GitHub Actions（`.github/workflows/ci.yml`）で、ビルド・再リンクの有無・上記テスト・norminette を実行する

### テストマップ（`map/`）

| ファイル | 内容 |
| --- | --- |
| `lantern.ber` | 3 つの結晶と施錠された出口がある迷路 |
| `map_correct.ber`, `map_minimal.ber` | 正常なマップ |
| `map_empty.ber` | 空ファイル |
| `map_empty_line.ber` | 途中に空行 |
| `map_not_rectangle.ber` | 長方形でない |
| `map_unknown_char.ber` | 未知の文字 |
| `map_nul_byte.ber` | NUL バイトの後に不正な内容 |
| `map_bad_last_line.ber` | 最終行だけが不正 |
| `map_not_closed.ber` | 壁で囲まれていない |
| `map_one_line.ber` | 1 行だけ |
| `map_no_player.ber` / `map_noexit.ber` / `map_no_collect.ber` | P / E / C がない |
| `map_multiplayer.ber` | プレイヤーが複数 |
| `map_unreachable.ber` | 収集アイテム・出口に到達できない |
| `map_exit_blocks.ber` | 出口を通らないと取れない収集アイテム（出口は収集完了まで通れない） |

## ✅ 実装機能

### 必須機能

- [x] マップ読み込み・検証
- [x] グラフィック表示
- [x] キー入力処理
- [x] 移動制限（壁判定）
- [x] 収集アイテム取得
- [x] ゲームクリア判定
- [x] 移動カウンター
- [x] 適切な終了処理

## 描画と経路判定

- 1 マスは 64 × 64 px。マップが画面より大きい場合は、プレイヤーの移動に合わせて表示範囲がスクロールします。
- 初回表示、移動の成功、ウィンドウの再表示時に描画します。
- 開始位置からの探索にはヒープ上のスタックを使います。出口の位置は記録し、その先を通らずにすべての結晶へ到達できるかを調べます。

---

**作成者**: 42 Student
**プロジェクト**: So_long
**環境**: Linux (Ubuntu/Debian 推奨)
