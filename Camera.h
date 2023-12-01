#pragma once

///
/// キャプチャデバイス関連の基底クラスの定義
///
/// @file
/// @author Kohe Tokoi
/// @date November 15, 2022
///

// 補助プログラム
#include "gg.h"
using namespace gg;

// キャプチャを非同期で行う
#include <thread>
#include <mutex>

///
/// チャネル数からフォーマットを求める
///
/// @param channels フレームのチャネル数
/// @return テクスチャのフォーマット
///
inline
auto channelsToFormat(int channels)
{
  // OpenGL のテクスチャフォーマットのリスト
  static constexpr GLenum toFormat[]{ GL_RED, GL_RG, GL_RGB, GL_RGBA };

  // フォーマットを返す
  return toFormat[(channels - 1) & 3];
}

///
/// キャプチャデバイス関連の基底クラス
///
class Camera
{
protected:

  /// キャプチャしたフレームのサイズ
  std::array<GLsizei, 2> resolution;

  /// ムービーファイルの総フレーム数
  double frames;

  /// キャプチャした映像のフレーム間隔
  double interval;

  /// キャプチャされる映像のフレームのフォーマット
  GLenum format;

  /// フレームを GPU に送るために使う一時メモリ
  std::vector<GLubyte> pixels;

  /// 新しいフレームが取得されたときに true
  bool captured;

  /// キャプチャを非同期に行うためのスレッド
  std::thread thr;

  /// キャプチャを非同期に行うためのミューテックス
  std::mutex mtx;

  /// キャプチャスレッドが実行中なら true
  bool run;

  /// フレームをキャプチャする
  virtual void capture()
  {
  }

public:

  /// ムービーファイルのインポイント
  double in;

  /// ムービーファイルのアウトポイント
  double out;

  ///
  /// コンストラクタ
  ///
  Camera() :
    resolution{ 640, 480 },
    frames{ -1.0 },
    interval{ 10.0 },
    format{ GL_RGB },
    captured{ false },
    run{ false },
    in{ -1.0 },
    out{ -1.0 }
  {
  }

  ///
  /// コピーコンストラクタは使用しない
  ///
  Camera(const Camera& c) = delete;

  ///
  /// デストラクタ
  ///
  virtual ~Camera()
  {
    // キャプチャスレッドを停止する
    stop();

    // 一時メモリを空にする
    pixels.clear();
  }

  ///
  /// 代入演算子は使用しない
  ///
  Camera& operator=(const Camera& w) = delete;

  ///
  /// キャプチャスレッドを起動する
  ///
  void start()
  {
    // スレッドが起動状態であることを記録しておく
    run = true;

    // スレッドを起動する
    thr = std::thread([&] { this->capture(); });
  }

  ///
  /// キャプチャスレッドを停止する
  ///
  void stop()
  {
    // キャプチャスレッドが実行中なら
    if (run)
    {
      // キャプチャスレッドのループを止めて
      run = false;

      // 合流する
      thr.join();
    }

    // フレームを取得していないことにする
    captured = false;
  }

  ///
  /// キャプチャデバイスをロックしてフレームをテクスチャに転送する
  ///
  void transmit()
  {
    // 新しいフレームが取得されたときキャプチャデバイスのロックが成功したら
    if (captured && mtx.try_lock())
    {
      // フレームをテクスチャに転送して
      glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, resolution[0], resolution[1], format, GL_UNSIGNED_BYTE, pixels.data());

      // 次のフレームの取得を待つ
      captured = false;

      // キャプチャデバイスのロックを解除する
      mtx.unlock();
    }
  }

  ///
  /// キャプチャスレッドが実行中かどうか調べる
  ///
  /// @return キャプチャ中なら true
  ///
  auto isRunning() const
  {
    return run;
  }

  ///
  /// キャプチャ中のフレームの横の画素数を得る
  ///
  /// @return キャプチャ中のフレームの横の画素数
  ///
  auto getWidth() const
  {
    return resolution[0];
  }

  ///
  /// キャプチャ中のフレームの縦の画素数を得る
  ///
  /// @return キャプチャ中のフレームの縦の画素数
  ///
  auto getHeight() const
  {
    return resolution[1];
  }

  ///
  /// ムービーファイルの総フレーム数を得る
  ///
  /// @return ムービーファイルの総フレーム数
  ///
  auto getFrames() const
  {
    return frames;
  }

  ///
  /// キャプチャデバイスのフレームレートを得る
  ///
  /// @return キャプチャデバイスのフレームレート
  ///
  auto getFps() const
  {
    return 1000.0 / interval;
  }

  ///
  /// キャプチャしたフレームのフォーマットを調べる
  ///
  /// @return キャプチャしたフレームのフォーマット
  ///
  auto getFormat() const
  {
    return format;
  }

  ///
  /// キャプチャデバイスが開けたかどうか調べる
  ///
  /// @return キャプチャデバイスが開けていたら true
  ///
  virtual bool isOpened() const
  {
    return false;
  }

  ///
  /// 露出を一段階上げる
  ///
  virtual void increaseExposure()
  {
  }

  ///
  /// 露出を一段階下げる
  ///
  virtual void decreaseExposure()
  {
  }

  ///
  /// 利得を一段階上げる
  ///
  virtual void increaseGain()
  {
  }

  ///
  /// 利得を一段階下げる
  ///
  virtual void decreaseGain()
  {
  }
};
