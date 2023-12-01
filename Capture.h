#pragma once

///
/// ビデオキャプチャクラスの定義
///
/// @file
/// @author Kohe Tokoi
/// @date February 14, 2023
///

// 構成データ
#include "Config.h"

// OpenCV のビデオ入力
#include "CamCv.h"

// 標準ライブラリ
#include <cctype>

///
/// ビデオキャプチャクラス
///
class Capture
{
  /// キャプチャデバイスの番号
  int device;

  /// キャプチャに用いるコーデックの 4 文字
  std::string codec;

  /// キャプチャに用いるバックエンドの番号
  int apiPreference;

  /// キャプチャデバイス
  CamCv camera;

  /// フレームの格納先のテクスチャ
  GLuint texture;

  /// キャプチャデバイスのリスト (Windows の場合は DirectShow)
  static std::vector<std::string> deviceList;
#if defined(_MSC_VER)
  /// Media Foundation におけるキャプチャデバイスのリスト (Windows の場合)
  static std::vector<std::string> deviceListMF;
#endif

  /// コーデックのリスト
  static std::vector<decltype(codec)> codecList;

  /// バックエンドのリスト
  static std::map<decltype(apiPreference), std::string> apiList;

public:

  ///
  /// コンストラクタ
  ///
  Capture();

  ///
  /// コピーコンストラクタは使用しない
  ///
  Capture(const Capture&) = delete;

  ///
  /// デストラクタ
  ///
  virtual ~Capture();

  ///
  /// 代入演算子は使用しない
  ///
  Capture& operator=(const Capture&) = delete;

  ///
  /// テクスチャを作成する
  ///
  /// @param width 作成するテクスチャの横の画素数
  /// @param height 作成するテクスチャの縦の画素数
  /// @param pixels 作成するテクスチャに格納するデータのポインタ
  /// @param format 作成するテクスチャのフォーマット
  ///
  void create(GLsizei width, GLsizei height, const GLvoid* pixels, GLenum format);

  ///
  /// テクスチャを指定する
  ///
  void bind(int unit = 0) const
  {
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, texture);
  }

  ///
  /// 画像ファイルを読み込む
  ///
  /// @param filename 読み込む画像ファイル名
  /// @param repeat テクスチャの範囲外を繰り返すときは true
  ///
  bool load(const std::string& filename, bool repeat);

  ///
  /// 動画のキャプチャを開始する
  ///
  /// @param width キャプチャする画像の横の画素数
  /// @param height キャプチャする画像の縦の画素数
  /// @param fps キャプチャのフレームレート
  /// 
  bool start(int width, int height, double fps);

  ///
  /// 動画のキャプチャ中かどうか調べる
  ///
  /// @return 動画のキャプチャ中なら true
  ///
  explicit operator bool() const
  {
    return camera.isRunning();
  }

  ///
  /// キャプチャ中の動画の横の画素数を調べる
  ///
  /// @return キャプチャ中の動画の横の画素数
  ///
  auto getWidth() const
  {
    return camera.getWidth();
  }

  ///
  /// キャプチャ中の動画の縦の画素数を調べる
  ///
  /// @return キャプチャ中の動画の縦の画素数
  ///
  auto getHeight() const
  {
    return camera.getWidth();
  }

  ///
  /// キャプチャ中の動画のフレームレートを調べる
  ///
  /// @return キャプチャ中の動画の横の画素数
  ///
  auto getFps() const
  {
    return camera.getFps();
  }

  ///
  /// テクスチャを更新する
  ///
  void update();

  ///
  /// キャプチャデバイスのリストを得る
  ///
  /// @return キャプチャデバイスのリスト
  ///
  const std::vector<std::string>& getDeviceList() const;

  ///
  /// キャプチャデバイスを選択する
  ///
  /// @param selection 選択するデバイス
  ///
  void selectDevice(int selection);

  ///
  /// 選択されているキャプチャデバイスを得る
  ///
  /// @return 選択されているキャプチャデバイス
  ///
  auto getDevice() const
  {
    return device;
  }

  ///
  /// 選択されているキャプチャデバイスの名前を得る
  ///
  /// @return 選択されているキャプチャデバイスの名前
  ///
  const auto& getDeviceName() const
  {
    return getDeviceList()[device];
  }

  ///
  /// コーデックのリストを得る
  ///
  /// @return コーデックのリスト
  ///
  static const auto& getCodecList()
  {
    return codecList;
  }

  ///
  /// コーデックを選択する
  ///
  /// @param selection 選択するコーデックの番号
  ///
  void selectCodec(int selection);

  ///
  /// コーデックを比較する
  ///
  /// @param fourcc 比較するコーデック
  /// @return 現在のコーデックが引数 fourcc と一致していたら true
  ///
  bool compareCodec(const decltype(codec)& fourcc)
  {
    auto a{ *reinterpret_cast<const int*>(codec.data()) };
    auto b{ *reinterpret_cast<const int*>(fourcc.data()) };
    return a == b;
  }

  ///
  /// 選択されているコーデックの文字列を得る
  ///
  /// @return コーデックの 4 文字を格納する文字列
  ///
  const auto& getCodecString() const
  {
    return codec;
  }

  ///
  /// バックエンドのリストを得る
  ///
  /// @return バックエンドのリスト
  ///
  static const auto& getApiList()
  {
    return apiList;
  }

  ///
  /// バックエンドを選択する
  ///
  /// @param selection 選択するバックエンドの番号
  ///
  void selectApi(decltype(apiPreference) selection)
  {
    apiPreference = selection;
  }

  ///
  /// 選択されているバックエンドを得る
  ///
  const auto getApi() const
  {
    return apiPreference;
  }

  ///
  /// 選択されているバックエンドの文字列を得る
  ///
  /// @return 選択されているバックエンドの文字列
  ///
  const auto& getApiName() const
  {
    return apiList.at(apiPreference);
  }
};
