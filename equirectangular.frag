#version 410 core

//
// 正距円筒図法画像のサンプリング
//

// 背景テクスチャの半径と中心位置
uniform vec4 circle;

// 背景テクスチャ
uniform sampler2D image;

// フラグメントの色
layout (location = 0) out vec4 fc[6];

// 視線ベクトル
in vec3 vector[6];

void main(void)
{
  // 背景テクスチャのテクスチャ空間上のスケール (180/π = 57.2957795)
  vec2 scale = vec2(57.2957795, -57.2957795) / circle.st;

  // 背景テクスチャのテクスチャ空間上の中心位置
  vec2 center = circle.pq + 0.5;

  for (int i = 0; i < 6; ++i)
  {
    // テクスチャ座標を求める
    vec2 texcoord = atan(vector[i].xy, vec2(-vector[i].z, length(vector[i].xz))) * scale + center;

    // 画素の陰影を求める
    fc[i] = texture(image, texcoord);
  }
}
