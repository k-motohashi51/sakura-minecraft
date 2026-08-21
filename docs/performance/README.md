# Performance docs

GR-SAKURA版 `sakura-minecraft` の性能測定を、後から追記しやすい形で残すための小さなドキュメント一式です。

## ファイル

- `performance_data.json` — **編集する元データ**。新しい測定値はここへ追加します。
- `generate_performance_docs.py` — Markdown / HTML を再生成します。外部Pythonパッケージ不要です。
- `performance_log.md` — GitHubで読みやすい結果一覧。自動生成。
- `performance_dashboard.html` — グラフ付きの可視化。自動生成。

## 更新方法

```bash
cd docs/performance
python3 generate_performance_docs.py
```

その後、生成差分を確認してまとめてコミットします。

```bash
git add docs/performance
git commit -m "Update Sakura performance measurements"
git push
```

## データ追加の方針

性能が改善した変更だけでなく、悪化した変更・差がなかった変更も残します。これにより、後で同じ最適化を再試行する際に「以前どうだったか」を確認できます。
