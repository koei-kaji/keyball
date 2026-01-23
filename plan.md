# Keyball39 キーマップ移植計画

crkbd/keymaps/koei_kaji の設定を keyball39/keymaps/koei_kaji に移植する。

## 前提条件

### キーボードの違い

| 項目 | crkbd | keyball39 (right_ball) |
|------|-------|------------------------|
| キー数 | 3x6+3 = 42キー | 3x5+6+3 = 39キー |
| 最外列 | あり (XXXXXXXで無効化) | なし |
| サムキー | 左3 + 右3 | 左6 + 右3 |
| トラックボール | なし | あり (右側) |
| エンコーダー | あり | なし |

### crkbd で実質使用しているキー

```
Row 0:    Q    W    E    R    T  |  Y    U    I    O    P
Row 1:    A    S    D    F    G  |  H    J    K    L  TAB
Row 2:    Z    X    C    V    B  |  N    M    ,    .    /
Thumb: MDA  NAV  MSE            | SYM  NUM  DEL
```

→ 3x5 + 3サム構成なので、keyball39 (right_ball) にほぼ対応可能

## 変更対象ファイル

1. `qmk_firmware/keyboards/keyball/keyball39/keymaps/koei_kaji/config.h`
2. `qmk_firmware/keyboards/keyball/keyball39/keymaps/koei_kaji/rules.mk`
3. `qmk_firmware/keyboards/keyball/keyball39/keymaps/koei_kaji/keymap.c`

---

## Task 1: rules.mk の更新

### 追加する設定

```makefile
TAP_DANCE_ENABLE = yes
AUTO_SHIFT_ENABLE = yes
```

### 最終形

```makefile
RGBLIGHT_ENABLE = no
OLED_ENABLE = no
TAP_DANCE_ENABLE = yes
AUTO_SHIFT_ENABLE = yes
```

---

## Task 2: config.h の更新

### 削除する設定

- RGBLIGHT_EFFECT_* (RGBLIGHT無効化済みのため不要)
- AUTO_MOUSE_DEFAULT_LAYER (レイヤー構成が変わるため後で再設定)

### 追加する設定

```c
// Tapping
#undef TAPPING_TERM
#define TAPPING_TERM 145
#define QUICK_TAP_TERM 0

// Auto Shift
#define NO_AUTO_SHIFT_ALPHA
#define AUTO_SHIFT_TIMEOUT TAPPING_TERM
#define AUTO_SHIFT_NO_SETUP
```

### 維持する設定

```c
#define TAP_CODE_DELAY 5
#define POINTING_DEVICE_AUTO_MOUSE_ENABLE
```

### 検討事項

- `AUTO_MOUSE_DEFAULT_LAYER`: crkbd の L_MSE (2) に相当するレイヤーを指定
- MOUSEKEY_* 設定: keyball はトラックボールがあるため不要と思われる

---

## Task 3: keymap.c の更新

### 3.1 レイヤー定義の追加

```c
enum layers {
    L_BSE,  // base (0)
    L_NAV,  // navigation (1)
    L_MSE,  // mouse (2) - keyball の自動マウスレイヤー対象
    L_MDA,  // media (3)
    L_NUM,  // number (4)
    L_SYM,  // symbol (5)
    L_KBL,  // keyball (6) - keyball固有設定用
};
```

※ keyball 固有の設定 (CPI調整、スクロールモード等) 用にレイヤーを追加

### 3.2 タップダンス定義の追加

```c
enum my_tapdance {
    V_ESC,
};

tap_dance_action_t tap_dance_actions[] = {
    [V_ESC] = ACTION_TAP_DANCE_DOUBLE(KC_V, KC_ESC),
};
```

### 3.3 レイアウトマクロの選択

- `LAYOUT_right_ball` を使用 (トラックボールが右側の場合)
- または `LAYOUT_universal` (LAYOUT_no_ball) で全キー定義

### 3.4 キーマップの移植

#### keyball39 (LAYOUT_right_ball) のキー配置

```
L00, L01, L02, L03, L04,              R04, R03, R02, R01, R00,
L10, L11, L12, L13, L14,              R14, R13, R12, R11, R10,
L20, L21, L22, L23, L24,              R24, R23, R22, R21, R20,
L30, L31, L32, L33, L34, L35,    R35, R34,                R30
```

#### crkbd → keyball39 のマッピング

**L_BSE (ベースレイヤー):**
```
Row 0:    Q    W    E    R    T  |  Y    U    I    O    P
Row 1: CMD/A OPT/S CTL/D SFT/F  G  |  H SFT/J CTL/K OPT/L CMD/TAB
Row 2:    Z OPT/X    C TD(V)   B  |  N    M    , OPT/.    /
Thumb: ??? ??? ??? MDA NAV MSE | SYM NUM                DEL
```

※ 左サムが6キーあるため、3キー分の割り当てを検討する必要あり

#### 左サムキー (L30-L35) の割り当て

| キー | crkbd | keyball39 |
|------|-------|-----------|
| L30 | - | XXXXXXX |
| L31 | - | XXXXXXX |
| L32 | - | XXXXXXX |
| L33 | MO(L_MDA) | MO(L_MDA) |
| L34 | LT(L_NAV,KC_SPC) | LT(L_NAV,KC_SPC) |
| L35 | LT(L_MSE,KC_TAB) | LT(L_MSE,KC_TAB) |

#### 右サムキー (R35, R34, R30) の割り当て

| キー | crkbd | keyball39 案 |
|------|-------|--------------|
| R35 | LT(L_SYM,KC_ENT) | LT(L_SYM,KC_ENT) |
| R34 | LT(L_NUM,KC_BSPC) | LT(L_NUM,KC_BSPC) |
| R30 | KC_DEL | KC_DEL |

### 3.5 各レイヤーの移植

- L_NAV: ナビゲーション (矢印、ページ移動、編集操作)
- L_MSE: マウス → トラックボールでカーソル移動、MS_BTN1/2/3 でクリック、スクロールモード有効
- L_MDA: メディア (音量、再生制御)
- L_NUM: テンキー
- L_SYM: 記号
- L_KBL: keyball 固有 (CPI, スクロール, 自動マウスレイヤー設定)

### 3.6 layer_state_set_user の更新

```c
layer_state_t layer_state_set_user(layer_state_t state) {
    // L_MSE レイヤーでスクロールモード有効化
    keyball_set_scroll_mode(get_highest_layer(state) == L_MSE);
    return state;
}
```

### 3.7 不要コードの削除

- OLED関連コード (#ifdef OLED_ENABLE ブロック)
- ENCODER_MAP_ENABLE 関連 (keyball39 にエンコーダーなし)

---

## Task 4: config.h の AUTO_MOUSE_DEFAULT_LAYER 設定

自動マウスレイヤーを L_MSE (2) に設定:

```c
#define AUTO_MOUSE_DEFAULT_LAYER 2  // L_MSE
```

---

## 実装順序

1. [x] rules.mk の更新 (TAP_DANCE, AUTO_SHIFT 有効化)
2. [x] config.h の更新 (TAPPING_TERM, QUICK_TAP_TERM, Auto Shift 設定)
3. [x] keymap.c: レイヤー enum とタップダンス定義の追加
4. [x] keymap.c: L_BSE (ベースレイヤー) の実装
5. [x] keymap.c: L_NAV (ナビゲーション) の実装
6. [x] keymap.c: L_MSE (マウス) の実装
7. [x] keymap.c: L_MDA (メディア) の実装
8. [x] keymap.c: L_NUM (テンキー) の実装
9. [x] keymap.c: L_SYM (記号) の実装
10. ~~[ ] keymap.c: L_KBL (keyball固有) の実装~~
11. [ ] keymap.c: layer_state_set_user の更新
12. [ ] config.h: AUTO_MOUSE_DEFAULT_LAYER の設定
13. [ ] ビルド確認 (make compile)
14. [ ] 実機テスト

---

## 確認済み事項

1. **トラックボール位置**: 右側 → `LAYOUT_right_ball` 使用
2. **左サムキー**: L30, L31, L32 は XXXXXXX (無効)
3. **L_MSE レイヤー**: MS_BTN1, MS_BTN2, MS_BTN3 を配置 (クリック用)
4. **スクロールモード**: L_MSE レイヤーで有効化
