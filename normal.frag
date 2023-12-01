#version 410 core

//
// テクスチャ座標の位置の画素色をそのまま使う
//

// 背景テクスチャ
uniform sampler2D image;

// テクスチャ座標
in vec2 texcoord[6];

// フラグメントの色
layout (location = 0) out vec4 fc[6];

void main(void)
{
  // 画素の陰影を求める
  for (int i = 0; i < 6; ++i) fc[i] = texture(image, texcoord[i]);
}
