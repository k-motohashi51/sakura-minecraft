#include "sakura_input.hpp"


void sakuraInputInit()
{
    // 今は何もしない。
    // 後で実機のボタン / スティック初期化をここへ入れる。
}


GamepadState readSakuraInput()
{
    GamepadState input{};

    // 入力経路確認用。
    //
    // LOOK_SPEED=2.0 と組み合わせると
    // 0.25 * 2.0 = 0.5 rad/s となり、
    // これまでの自動回転と同じ速度になる。
    input.lookX = 0.25f;

    return input;
}