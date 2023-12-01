#pragma once

///
/// 入力装置の構成データクラスの定義
///
/// @file
/// @author Kohe Tokoi
/// @date November 15, 2022
///

// アプリケーションの設定
#include "GgApp.h"

// 展開用シェーダ
#include "Expand.h"

// 構成ファイルの読み取り補助
#include "parseconfig.h"

///
/// 入力装置固有のパラメータ
///
struct Intrinsics
{
  /// 入力装置の画角
  std::array<float, 2> fov;

  /// 入力装置の中心位置
  std::array<float, 2> center;

  /// 入力装置の解像度
  std::array<int, 2> resolution;

  /// 入力装置の周波数
  double frequency;

  ///
  /// 入力装置固有のパラメータの構造体のデフォルトコンストラクタ
  ///
  /// @note 構成ファイルが読めなかったときにしか使わない
  ///
  Intrinsics();

  ///
  /// パラメータを指定するときに使う入力装置固有のパラメータの構造体のコンストラクタ
  ///
  /// @param fov 縦横の画角
  /// @param center レンズの中心 (主点) の位置
  /// @param resolution カメラの解像度
  /// @param frequency カメラのフレームレート
  ///
  Intrinsics(const std::array<float, 2>& fov, const std::array<float, 2>& center, const std::array<int, 2> resolution, double frequency);

  ///
  /// 構成ファイルを読み込むときに使う入力装置固有のパラメータの構造体のコンストラクタ
  ///
  Intrinsics(const picojson::object& object);

  ///
  /// 装置固有のパラメータを変更する
  ///
  /// @param width フレームの横の画素数
  /// @param height フレームの縦の画素数
  /// @param fps フレームレート
  ///
  void set(int width, int height, double fps = 0.0);

  ///
  /// 装置の画角を変更する
  ///
  /// @param tangent (スクリーンの高さ/2)÷焦点距離＝焦点距離が1の時のスクリーンの高さ/2
  ///
  void setFov(float tangent);
};

///
/// 入力装置の構成データ
///
class Preference
{
  // 説明
  std::string description;

  // シェーダのソースファイル名
  std::array<std::string, 2> source;

  // この構成の展開用シェーダへのポインタ
  const Expand* shader;

  // すべての構成の展開用シェーダのリスト
  static std::map<std::string, Expand> shaderList;

public:

  /// 入力装置固有のパラメータ
  const Intrinsics intrinsics;

  ///
  /// 入力装置の構成データのデフォルトコンストラクタ
  ///
  /// @note 構成ファイルが読めなかったときにしか使わない
  ///
  Preference();

  ///
  /// シェーダのソースファイルを指定するときに使う入力装置の構成データのコンストラクタ
  ///
  /// @param description 説明
  /// @param vert バーテックスシェーダのソースファイル名
  /// @param frag フラグメントシェーダのソースファイル名
  /// @param intrinsics 入力装置固有のパラメータ
  ///
  Preference(const std::string& description, const std::string& vert, const std::string& frag,
    const Intrinsics& intrinsics = Intrinsics{});

  ///
  /// 構成ファイルを読み込むときに使う入力装置の構成データのコンストラクタ
  ///
  Preference(const picojson::object& object);

  ///
  /// デストラクタ
  ///
  virtual ~Preference();

  ///
  /// シェーダをビルドする
  ///
  void buildShader();

  ///
  /// 説明を取り出す
  ///
  /// @return 構成の説明文
  ///
  const auto& getDescription() const
  {
    return description;
  }

  ///
  /// シェーダを取り出す
  ///
  /// @return この構成のシェーダの参照
  ///
  const auto& getShader() const
  {
    return *shader;
  }

  ///
  /// シェーダを検索する
  ///
  /// @param key シェーダの検索キー
  ///
  static const auto& getShader(std::string& key)
  {
    return shaderList.at(key);
  }

  ///
  /// JSON オブジェクトに構成を格納する
  ///
  /// @param object 格納先の JSON オブジェクト
  ///
  void setPreference(picojson::object& object) const;
};
