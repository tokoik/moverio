#version 410 core

//
// 等距離射影方式の横向き魚眼レンズ画像の平面展開
//

// スクリーンの格子間隔
uniform vec2 gap;

// スクリーンの大きさと中心位置
uniform vec4 screen;

// スクリーンまでの焦点距離
uniform float focal;

// スクリーンを回転する変換行列
uniform mat4 rotation;

// ６面体に投影するための変換行列
uniform mat4 cube[6];

// 背景テクスチャの半径と中心位置
uniform vec4 circle;

// 背景テクスチャ
uniform sampler2D image;

// テクスチャ座標
out vec2 texcoord[6];

void main(void)
{
  // 背景テクスチャのサイズ
  vec2 size = vec2(textureSize(image, 0));

  // 背景テクスチャのテクスチャ空間上のスケール (180/π = 57.2957795)
  vec2 scale = vec2(57.2957795, -57.2957795) * size.yx / (size.x * circle.st);

  // 背景テクスチャのテクスチャ空間上の中心位置
  vec2 center = circle.pq + 0.5;

  // 頂点位置
  //   各頂点において gl_VertexID が 0, 1, 2, 3, ... のように割り当てられるから、
  //     x = gl_VertexID >> 1      = 0, 0, 1, 1, 2, 2, 3, 3, ...
  //     y = 1 - (gl_VertexID & 1) = 1, 0, 1, 0, 1, 0, 1, 0, ...
  //   のように GL_TRIANGLE_STRIP 向けの頂点座標値が得られる。
  //   y に gl_InstaceID を足せば glDrawArrayInstanced() のインスタンスごとに y が変化する。
  //   これに格子の間隔 gap をかけて 1 を引けば縦横 [-1, 1] の範囲の点群 position が得られる。
  int x = gl_VertexID >> 1;
  int y = gl_InstanceID + 1 - (gl_VertexID & 1);
  vec2 position = vec2(x, y) * gap - 1.0;

  // 頂点位置をそのままラスタライザに送ればクリッピング空間全面に描く
  gl_Position = vec4(position, 0.0, 1.0);

  // スクリーン上の点の位置と視線ベクトル
  //   position にスクリーンの大きさ screen.st をかけて中心位置 screen.pq を足せば、
  //   スクリーン上の点の位置 p が得られるから、原点にある視点からこの点に向かう視線は、
  //   焦点距離 focal を Z 座標に用いて (p, -focal) となる。
  //   これを回転したあと正規化して、その方向の視線単位ベクトルを得る。
  vec2 p = position * screen.st + screen.pq;

  // 視線ベクトルを各面に振り分ける
  for (int i = 0; i < 6; ++i)
  {
    // 各面に向かう視線ベクトル
    vec3 vector = normalize(mat3(rotation * cube[i]) * vec3(p, -focal));

    // テクスチャ座標
    texcoord[i] = acos(-vector.z) * normalize(vector.xy) * scale + center;
  }
}
