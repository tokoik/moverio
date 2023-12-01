#version 410 core

//
// RICOH THETA S の二重魚眼画像の平面展開
//

// 背景テクスチャ
uniform sampler2D image;

// テクスチャ座標
in vec2 texcoord_b[6];
in vec2 texcoord_f[6];

// 前後のテクスチャの混合比
in float blend[6];

// フラグメントの色
layout (location = 0) out vec4 fc[6];

void main(void)
{
  for (int i = 0; i < 6; ++i)
  {
    // 前後のテクスチャの色をサンプリングする
    vec4 color_b = texture(image, texcoord_b[i]);
    vec4 color_f = texture(image, texcoord_f[i]);

    // サンプリングした色をブレンドしてフラグメントの色を求める
    fc[i] = mix(color_b, color_f, blend[i]);
  }
}
