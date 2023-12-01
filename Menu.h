#pragma once

///
/// メニューの描画クラスの定義
///
/// @file
/// @author Kohe Tokoi
/// @date November 30, 2023
///

// 構成データ
#include "Config.h"

// 映像入力
#include "Capture.h"

// ファイルダイアログ
#include "nfd.h"

///
/// メニューの描画
///
class Menu
{
  // イメージの描画クラスから参照する
  friend class Image;

  // シーンの描画クラスから参照する
  friend class Scene;

  // オリジナルの構成データ
  const Config& defaults;

  // 構成データのコピー
  Config config;

  // CAD データ
  std::unique_ptr<const GgSimpleObj> model;

  // 光源データ
  std::unique_ptr<const GgSimpleShader::LightBuffer> light;

  // シェーダ
  std::unique_ptr<const GgSimpleShader> shader;

  // ファイルパスを取得する
  bool getFilePath(std::string& path, const nfdfilteritem_t* filter);

  // 映像入力
  Capture capture;

  // 選択中のキャプチャデバイス番号
  int device;

public:

  ///
  /// コンストラクタ
  ///
  Menu(const Config& config);

  // コピーコンストラクタは封じる
  Menu(const Menu& menu) = delete;

  ///
  /// デストラクタ
  ///
  virtual ~Menu();

  // 代入演算子は封じる
  Menu& operator=(const Menu& menu) = delete;

  ///
  /// メニューを表示する
  ///
  void show();
};
