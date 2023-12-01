#pragma once

///
/// シーンの描画クラスの定義
///
/// @file
/// @author Kohe Tokoi
/// @date November 15, 2022
///

// メニュー
#include "Menu.h"

///
/// シーンの描画クラス
///
class Scene
{
  // 光源
  const GgSimpleShader::LightBuffer& light;

  // モデル
  const GgSimpleObj& model;

  // シェーダ
  const GgSimpleShader& shader;

public:

  ///
  /// コンストラクタ
  ///
  Scene(const Menu& menu);

  ///
  /// デストラクタ
  ///
  virtual ~Scene();

  ///
  /// シーンを描画する
  ///
  void draw(const GgMatrix& mp, const GgMatrix& mv) const;
};
