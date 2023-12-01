///
/// 入力装置の構成データクラスの実装
///
/// @file
/// @author Kohe Tokoi
/// @date November 15, 2022
///
#include "Preference.h"

//
// 入力装置固有のパラメータの構造体のデフォルトコンストラクタ
//
Intrinsics::Intrinsics() :
  Intrinsics{ { 50.03f, 38.58f }, { 0.0f, 0.0f }, { 640, 480 }, 30.0 }
{
}

///
/// パラメータを指定するときに使う入力装置固有のパラメータの構造体のコンストラクタ
///
/// @param fov 縦横の画角
/// @param center レンズの中心 (主点) の位置
/// @param resolution カメラの解像度
/// @param frequency カメラのフレームレート
///
Intrinsics::Intrinsics(const std::array<float, 2>& fov, const std::array<float, 2>& center, const std::array<int, 2> resolution, double frequency) :
  fov{ fov },
  center{ center },
  resolution{ resolution },
  frequency{ frequency }
{
}

//
// 入力装置固有のパラメータの構造体のコンストラクタ
//
Intrinsics::Intrinsics(const picojson::object& object)
{
  // 入力装置の画角
  getValue(object, "fov", fov);

  // 入力装置の中心位置
  getValue(object, "center", center);

  // 入力装置の解像度
  getValue(object, "resolution", resolution);

  // 入力装置の周波数
  getValue(object, "frequency", frequency);
}

//
// 装置固有のパラメータを変更する
//
void Intrinsics::set(int width, int height, double fps)
{
  // 装置固有のパラメータを構成データを設定する
  resolution[0] = width;
  resolution[1] = height;
  frequency = fps;
}

//
// 装置の画角を変更する
//
void Intrinsics::setFov(float tangent)
{
  // フレームの縦横比
  const auto aspect{ static_cast<float>(resolution[0]) / static_cast<float>(resolution[1]) };

  // 画角を求める
  fov[0] = atan(tangent * aspect) * 114.59156f;
  fov[1] = atan(tangent) * 114.59156f;
}

//
// 入力装置の構成データのデフォルトコンストラクタ
//
Preference::Preference() :
  Preference{ "Default", "orthographic.vert", "normal.frag" }
{
}

//
// シェーダのソースファイルを指定するときに使う入力装置の構成データのコンストラクタ
//
Preference::Preference(const std::string& description, const std::string& vert, const std::string& frag, const Intrinsics& intrinsics) :
  description{ description },
  source{ vert, frag },
  shader{ nullptr },
  intrinsics{ intrinsics }
{
}

//
// 構成ファイルを読み込むときに使う入力装置の構成データのコンストラクタ
//
Preference::Preference(const picojson::object& object) :
  shader{ nullptr },
  intrinsics{ object }
{
  // 説明の文字列
  getString(object, "description", description);

  // 展開用シェーダのファイル名
  getString(object, "shader", source);
}

//
// 構成データのデストラクタ
//
Preference::~Preference()
{
  // static メンバにしている std::map の中身を先に消去しておく
  shaderList.clear();
}

//
// シェーダをビルドする
//
void Preference::buildShader()
{
  // ソースファイル名をつないでシェーダを検索するキーを作る
  auto key{ source[0] + "\t" + source[1] };

  // キーがシェーダリストに無ければシェーダを構築して追加する
  shader = &shaderList.try_emplace(key, source[0], source[1]).first->second;
}

//
// 構成を JSON オブジェクトに格納する
//
void Preference::setPreference(picojson::object& object) const
{
  // 説明の文字列
  setString(object, "description", description);

  // 展開用シェーダのファイル名
  setString(object, "shader", source);

  // カメラの画角
  setValue(object, "fov", intrinsics.fov);

  // カメラの中心位置
  setValue(object, "center", intrinsics.center);

  // カメラの解像度
  setValue(object, "resolution", intrinsics.resolution);

  // カメラの周波数
  setValue(object, "frequency", intrinsics.frequency);
}

// すべての構成のシェーダーのリスト
std::map<std::string, Expand> Preference::shaderList;
