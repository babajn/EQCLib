# 段階5 EQCLib のセル当たりコスト

基準は `99f2b665a5dcb6b95a739e1d3cb3eedcb7a43805`。開発クローンがクリーンであることを確認し、`perf/pow-cost` を切った。製品アーカイブは ASURA の `eqclib` と同じ `make -C src GSL_DIR=… libEQCLib.a` で作り、GCCの既定 `-O3 -ffast-math` とモジュール別の `-fno-fast-math` を維持した。 [ASURA側の第5段階記録](../../asura_chemodust/dev/docs/dust_refactor_stage5.md)

## 以前の試行と照合資材

`99f2b66` は温度・G0・Zdで決まるダスト表面再結合の因子を電荷探索で使い回す。以前の追試では、温度が動く完全非平衡で準備のコストを省き、炭素平衡の局所係数の初期化を必要な分岐に移した。18ファイル・60,460レコードで `50f21ea` とビット一致し、当時のB25相当H₂モードの所要時間は90.7%だった。`exp_log_variant.patch` は `pow(ψ, …)` 2回を `log` 1回と `exp` 2回に置き換えたが、完全非平衡でUが最大約16%、電子数密度が最大約75%ずれたと記録されている。この案は見送られている。 [採用時の引き継ぎ](../../eqclib_perf_review/eqclib-ab-adoption-b25-handoff.md) · [exp/log案と回帰資材](../../eqclib_perf_review/codex_prompt.md)

第5段階では `regress.c`、`run.sh`、`cmp.sh` のコピーで `99f2b66` の対照を再生成した。円盤のCR加熱B／native、SNR、CO、H II領域の平衡・完全非平衡・H₂のみ非平衡・冷却率を含む18ファイルを比較した。`cmp.sh` の表示に加え、ステータスと非有限値を別に照合し、全フィールドの最大相対差を計算した。元の `timing.sh` は版名を退避して5回ずつ測る実装であることを確認した。今回の速度比較には保存セルを使った。 [過去資材の確認記録](../../.archive/asura_dust_stage5/analysis/prior-work.md) · [60,460レコードの判定](../../.archive/asura_dust_stage5/analysis/legacy-cases.tsv) · [項目別の相対差](../../.archive/asura_dust_stage5/analysis/legacy-fields.tsv)

## 累乗の呼び出し元

`-pg` 専用アーカイブを別にビルドした。最適化レベルと各モジュールの浮動小数点フラグは維持し、追加のインライン禁止は指定しなかった。gprof の呼び出しグラフに加え、製品アーカイブにリンク時の `--wrap` を使い、ソルバーの内側で生じた実呼び出しを1周ずつカウントした。`objdump` と `addr2line` で機械語の呼び出しとインライン元を照合した。gprof の計時は関数入口の計装の影響を受けるため、回数は製品アーカイブによる記録を採用した。表初期化の多数の `pow(10, …)` は別途観測され、下記のソルバー内の分母には含まない。 [典型の呼び出しグラフ](../../.archive/asura_dust_stage5/callers/gprof-typical.txt) · [重い集合の呼び出しグラフ](../../.archive/asura_dust_stage5/callers/gprof-heavy.txt)

| 主な箇所（基準の行） | 底 | 指数 | 製品の機械語 |
| --- | --- | --- | --- |
| `GrainSurfaceChemistry.c:72` 1つ目 | 電荷パラメーター ψ | `C[2]`（イオンで異なる定数） | `pow` 呼び出しあり |
| 同 2つ目 | ψ | `C[2] - C[5] - C[6]*log(T)`（変数） | `pow` 呼び出しあり |
| `GrainSurfaceChemistry.c:65` | 温度T | `C[4]`（イオンで異なる定数） | `pow` 呼び出しあり |
| `Xray.c:58` | 10 | 電子分率・柱密度の式（変数） | `pow` 呼び出しあり |
| `MoleculeChemistry.c:308,310` | T、`1+6.761e-6*T` | 0.1121、4.1881、−5.6881（固定の非整数） | 3箇所に `pow` 呼び出しあり |
| `CollisionalGasPhaseChemistry.c:283,335` | 温度の逆数に比例する `lamb` | 1.500（固定の非整数） | `sqrtsd` と乗算に展開済み。同じ行の0.407と−2.242は `pow` |
| `CollisionalGasPhaseChemistry.c:354` | T | −1.5（固定の非整数） | 平方根と乗除算に展開済み。同じ行の−0.61は `pow` |
| `FineStructureLines.c:1019,1103` | `0.01*T` | −0.5（半整数） | 平方根と除算に展開済み |
| `GrainSurfaceChemistry.c:269` | ダスト温度の近似 `T0` | 6.0（整数） | B25の既定ビルドでこのブロックは無効 |

固定電荷の再結合で使う2つの `pow(ψ, …)` は、初期化を除くと典型の38.3%、重い集合の67.7%の累乗呼び出しを占めた。源泉一覧では、一行に複数の式がある場合に同じ機械語アドレスを併記する。上表では定数指数の置き換え済み箇所を逆アセンブルで個別に切り分けた。 [ソースの式・底・指数の一覧](../../.archive/asura_dust_stage5/analysis/pow-source-expressions.tsv) · [実呼び出しのアドレスと回数](../../.archive/asura_dust_stage5/analysis/runtime-pow-sites.tsv) · [機械語の抜粋](../../.archive/asura_dust_stage5/analysis/pow-disassembly-excerpts.txt)

## 段階(a)・(b)

- `(a)` `cea1fac` はダスト再結合係数を準備するとき、4イオンで同じ `log(T)` を共有する。直接計算の分岐と指数式の演算順は維持した。典型5,382セルでソルバー内の `log` は890,366→609,671回、重い2,801セルで530,252→302,477回。累乗回数は同じ。
- `(b)` `299d149` は同じ電子密度を試す間、H II用のダスト表面再結合率をO IIにも渡す。O IIの `0.25 × H II` と各イオン種の演算順は維持した。一時変数を電荷試行のスタックに置き、既存の単独の反応率APIはその場で評価する。累乗は典型で11,447,496→10,570,040回（−7.7%）、重い集合で20,765,584→17,951,896回（−13.5%）。 [実呼び出し数](../../.archive/asura_dust_stage5/analysis/math-call-counts.tsv)

両コミットで `make -C test check cell-check` と2スレッドの `make -C test benchmark` が通り、OpenMPの18組すべてで不一致0件だった。既存の18ファイルと、ASURAからの保存31,931セルのすべてのステータスと出力バイトが一致した。U・T・fH₂・xe と他の倍精度フィールドの最大相対差・99.9パーセンタイルは0。 [段階(a)の本体試験](../../.archive/asura_dust_stage5/analysis/a-check.log) · [段階(b)の本体試験](../../.archive/asura_dust_stage5/analysis/b-check.log) · [保存セルの判定](../../.archive/asura_dust_stage5/analysis/replay-core-fields.tsv)

ダスト表面再結合の直接・準備済み経路では、T・G0・Zd・電子密度に符号付きゼロ、負値、NaN、±∞等を組み合わせた。候補とも16万個の結果が基準と全バイト一致した。試験は戻り値の比較で、浮動小数点例外フラグの発生回数は計測していない。 [境界入力の照合](../../.archive/asura_dust_stage5/analysis/grain-edge-cases.tsv)

| コミット | 全保存セル | 典型 | 重い集合 |
| --- | ---: | ---: | ---: |
| `cea1fac` | 99.30% | 99.10% | 98.95% |
| `299d149` | 94.40% | 95.26% | 92.62% |

CPU 8で各セルを5回解いた中央値の和を求め、3周の計測順を入れ替えた。表は各周で得た和の中央値の基準比。時間の揺れを含むため段階(a)単独の約1%は効果の大きさを限定して読む。 [保存セルの時間](../../.archive/asura_dust_stage5/analysis/replay-speed.tsv) · [3周の生集計](../../.archive/asura_dust_stage5/analysis/replay-timing-rounds.tsv)

## ASURAでの結果と段階(c)

`thermal` のランク0で、(b)の `EQCLibTryAdvanceCell` は8.008→7.403秒、冷却全体は8.728→8.076秒、ループ内は12.552→11.818秒。`off` も短縮し、両構成・両候補のチェックポイントと全体量がfast基準に一致した。段階(c)では温度や電荷の区間を次の試行に使う方法を検討する。反復数の削減と誤差・根の選択の確認が残っている。 [B25と段階(c)の詳細](../../asura_chemodust/dev/docs/dust_refactor_stage5.md) · [コマンド](../../.archive/asura_dust_stage5/analysis/commands.sh) · [SHA256SUMS](../../.archive/asura_dust_stage5/SHA256SUMS)
