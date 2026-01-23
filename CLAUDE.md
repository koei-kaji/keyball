# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

Keyball39のカスタムキーマップ(`koei_kaji`)を管理するリポジトリ。

## Build Commands

```bash
# キーマップの編集
make kaji

# ファームウェアのコンパイル（qmkディレクトリが ../qmk/ にある前提）
make compile
```

## Target Files

編集対象は `qmk_firmware/keyboards/keyball/keyball39/keymaps/koei_kaji/` のみ:
- `keymap.c` - キーレイアウト
- `config.h` - Keyball設定
- `rules.mk` - ビルド設定

## Custom Keycodes Reference

Keyball特有のキーコード（`lib/keyball/keycodes.md`参照）:
- `CPI_I100`/`CPI_D100`: CPI調整（±100）
- `SCRL_TO`/`SCRL_MO`: スクロールモード切替
- `SCRL_DVI`/`SCRL_DVD`: スクロール速度調整
- `AML_TO`: 自動マウスレイヤー切替
- `SSNP_VRT`/`SSNP_HOR`/`SSNP_FRE`: スクロールスナップモード
- `KBC_SAVE`: 設定をEEPROMに保存
