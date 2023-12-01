///
/// ビデオキャプチャクラスの実装
///
/// @file
/// @author Kohe Tokoi
/// @date February 14, 2023
///
#include "Capture.h"

// OpenCV の静止画入力
#include "CamImage.h"

// リンクする OpenCV のライブラリ
#if defined(_MSC_VER)
#  define CV_VERSION_STR CVAUX_STR(CV_MAJOR_VERSION) CVAUX_STR(CV_MINOR_VERSION) CVAUX_STR(CV_SUBMINOR_VERSION)
#  if defined(_DEBUG)
#    define CV_EXT_STR "d.lib"
#  else
#    define CV_EXT_STR ".lib"
#  endif
#  pragma comment(lib, "opencv_core" CV_VERSION_STR CV_EXT_STR)
#  pragma comment(lib, "opencv_imgproc" CV_VERSION_STR CV_EXT_STR)
#  pragma comment(lib, "opencv_imgcodecs" CV_VERSION_STR CV_EXT_STR)
#  pragma comment(lib, "opencv_videoio" CV_VERSION_STR CV_EXT_STR)
#  pragma comment(lib, "opencv_calib3d" CV_VERSION_STR CV_EXT_STR)
#  pragma comment(lib, "opencv_aruco" CV_VERSION_STR CV_EXT_STR)
#endif

//
// コンストラクタ
//
Capture::Capture() :
  device{ 0 },
  codec{ codecList[0] },
#if defined(_MSC_VER)
  apiPreference{ cv::CAP_MSMF },
#elif defined(__APPLE__)
  apiPreference{ cv::CAP_AVFOUNDATION },
#else
  apiPreference{ cv::CAP_ANY },
#endif
  texture{ 0 }
{
  // カメラデバイスのリストを作る
  extern void getCameraList(std::vector<std::string>&list);
  if (deviceList.empty()) getCameraList(deviceList);
#if defined(_MSC_VER)
  extern void getCameraListMF(std::vector<std::string>&list);
  if (deviceListMF.empty()) getCameraListMF(deviceListMF);
#endif
}

//
// デストラクタ
//
Capture::~Capture()
{
  // 0 番のテクスチャを削除しても何も起こらないはずだが
  // OpenGL がまだ初期化されていないときに例外が発生したりすると
  // glDeleteTExtures() にまだエントリポイントが格納されていない
  if (texture > 0) glDeleteTextures(1, &texture);
}

//
// テクスチャを作成する
//
void Capture::create(GLsizei width, GLsizei height, const GLvoid* pixels, GLenum format)
{
  // 以前のテクスチャを破棄する
  glDeleteTextures(1, &texture);

  // テクスチャを作成する
  glGenTextures(1, &texture);
  glBindTexture(GL_TEXTURE_2D, texture);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, format, GL_UNSIGNED_BYTE, pixels);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
}

//
// 画像ファイルをテクスチャに読み込む
//
bool Capture::load(const std::string& filename, bool repeat)
{
  // 画像データ
  CamImage image;

  // 画像ファイルを読み込んで
  if (!image.open(filename)) return false;

  // 今まで使っていたテクスチャを捨てて新しいテクスチャを作る
  create(image.getWidth(), image.getHeight(), nullptr, image.getFormat());

  // テクスチャに転送する
  image.transmit();

  // 読み込み成功
  return true;
}

//
// 動画のキャプチャを開始する
//
bool Capture::start(int width, int height, double fps)
{
  // キャプチャを停止
  camera.stop();

  // カメラを閉じる
  camera.close();

  // カメラデバイスが開けなかったらエラー
  if (!camera.open(device, width, height, fps, codec.c_str(), apiPreference)) return false;

  // カメラデバイスが開けたら特性を保存しておく
  width = camera.getWidth();
  height = camera.getHeight();
  fps = camera.getFps();
  camera.getCodec(codec);

  // 以前のテクスチャを捨てて新しいテクスチャを確保する
  create(width, height, nullptr, GL_BGR);

  // キャプチャを開始する
  camera.start();

  // キャプチャ開始成功
  return true;
}

//
// テクスチャを更新する
//
void Capture::update()
{
  // テクスチャを指定する
  bind();

  // キャプチャした画像を背景用のテクスチャに転送する
  camera.transmit();
}

// キャプチャデバイスのリスト (Windows の場合は DirectShow)
std::vector<std::string> Capture::deviceList;
#if defined(_MSC_VER)
// Media Foundation におけるキャプチャデバイスのリスト (Windows の場合)
std::vector<std::string> Capture::deviceListMF;
#endif

//
// キャプチャデバイスのリストを得る
//
const std::vector<std::string>& Capture::getDeviceList() const
{
#if defined(_MSC_VER)
  if (apiPreference == cv::CAP_MSMF) return deviceListMF;
#endif
  return deviceList;
}

//
// キャプチャデバイスを選択する
//
void Capture::selectDevice(int selection)
{
  if (selection < 0) return;
#if defined(_MSC_VER)
  if (apiPreference == cv::CAP_MSMF && selection >= static_cast<int>(deviceListMF.size())) return;
#endif
  if (selection >= static_cast<int>(deviceList.size())) return;
  device = selection;
}

// コーデックのリスト
std::vector<decltype(Capture::codec)> Capture::codecList
{
  { "" },
  { "MJPG" },
  { "H264" },
  { "YUY2" },
  { "NV12" }
};

//
// コーデックを選択する
//
void Capture::selectCodec(int selection)
{
  if (selection < 0) return;
  if (selection >= static_cast<int>(codecList.size())) return;
  codec = codecList[selection];
}

// バックエンドのリスト
std::map<decltype(Capture::apiPreference), std::string> Capture::apiList
{
#if defined(_MSC_VER)
  { cv::CAP_MSMF, "Media Foundation" },
  { cv::CAP_DSHOW, "Direct Show" },
#elif defined(__APPLE__)
  { cv::CAP_AVFOUNDATION, "AV Foundation" },
#endif 
  { cv::CAP_GSTREAMER, "GStreamer" },
  { cv::CAP_ANY, "Any" }
};

#if defined(_MSC_VER)

#include <dshow.h>
#pragma comment(lib, "strmiids")

//
// ビデオデバイスの一覧を作る
//
//   Refer to the following web page.
//     https://docs.microsoft.com/en-us/windows/win32/directshow/selecting-a-capture-device
//     https://www.geekpage.jp/programming/directshow/list-capture-device.php
//     http://www.antillia.com/sol9.2.0/4.25.html
//
void getCameraList(std::vector<std::string>& list)
{
  // COM を開く
  HRESULT hr{ CoInitialize(nullptr) };
  if (FAILED(hr)) return;

  // デバイスの列挙子を作成する
  ICreateDevEnum* pDevEnum{ nullptr };
  hr = CoCreateInstance(CLSID_SystemDeviceEnum, NULL, CLSCTX_INPROC_SERVER, IID_ICreateDevEnum,
    reinterpret_cast<PVOID*>(&pDevEnum));

  // 列挙子が作れなかったら戻る
  if (FAILED(hr)) return;

  // デバイスの列挙子の異名を作成する 
  IEnumMoniker* pEnumMoniker{ nullptr };
  hr = pDevEnum->CreateClassEnumerator(CLSID_VideoInputDeviceCategory, &pEnumMoniker, 0);

  // デバイスの列挙子はもういらないので開放する
  pDevEnum->Release();

  // 列挙子の異名が作れなかったら戻る
  if (FAILED(hr)) return;

  // 列挙子の異名が一つもなければ戻る
  if (!pEnumMoniker) return;

  // 列挙子の異名の取り出し先
  IMoniker* pMoniker{ nullptr };

  // 列挙子の異名を一つずつ取り出す
  while (pEnumMoniker->Next(1, &pMoniker, nullptr) == S_OK)
  {
    // プロパティバッグの場所を取り出す
    IPropertyBag* pPropertyBag;
    hr = pMoniker->BindToStorage(0, 0, IID_IPropertyBag, reinterpret_cast<void**>(&pPropertyBag));

    // プロパティバッグの場所が取り出せなかった次に行く
    if (FAILED(hr))
    {
      pMoniker->Release();
      continue;
    }

    // FriendlyName の格納場所
    VARIANT friendlyName;
    VariantInit(&friendlyName);

    // FriendlyName を取得する
    hr = pPropertyBag->Read(L"FriendlyName", &friendlyName, 0);

    // Friendly Name を保存する
    list.emplace_back(FAILED(hr) ? "Unknown" : TCharToUtf8(friendlyName.bstrVal));

    // FriendlyName の格納場所を消去する
    VariantClear(&friendlyName);

    // プロパティバッグを解放する
    pMoniker->Release();
    pPropertyBag->Release();
  }

  // デバイスの列挙子の異名を開放する
  pEnumMoniker->Release();

  // COM を閉じる
  CoUninitialize();
}

#include <Mfidl.h>
#include <Mfapi.h>
#include <Mferror.h>
#pragma comment(lib, "mf.lib")
#pragma comment(lib, "mfplat.lib")

//
// ビデオデバイスの一覧を作る
//
//   Refer to the following web page.
//     https://docs.microsoft.com/ja-jp/windows/win32/medfound/audio-video-capture-in-media-foundation
//
void getCameraListMF(std::vector<std::string>& list)
{
  // Create an attribute store to hold the search criteria.
  IMFAttributes* pConfig{ NULL };
  HRESULT hr{ MFCreateAttributes(&pConfig, 1) };

  // Request video capture devices.
  if (SUCCEEDED(hr))
  {
    hr = pConfig->SetGUID(
      MF_DEVSOURCE_ATTRIBUTE_SOURCE_TYPE,
      MF_DEVSOURCE_ATTRIBUTE_SOURCE_TYPE_VIDCAP_GUID
    );
  }

  // Enumerate the devices,
  IMFActivate** ppDevices{ NULL };
  UINT32 count{ 0 };
  if (SUCCEEDED(hr))
  {
    hr = MFEnumDeviceSources(pConfig, &ppDevices, &count);
  }

  for (DWORD i = 0; i < count; i++)
  {
    // Try to get the display name.
    WCHAR* szFriendlyName{ NULL };
    UINT32 cchName{ 0 };
    HRESULT hr{
      ppDevices[i]->GetAllocatedString(MF_DEVSOURCE_ATTRIBUTE_FRIENDLY_NAME,
      &szFriendlyName, &cchName)
    };

    if (SUCCEEDED(hr))
    {
      list.emplace_back(TCharToUtf8(szFriendlyName));
    }
    CoTaskMemFree(szFriendlyName);
  }

  for (DWORD i = 0; i < count; i++)
  {
    ppDevices[i]->Release();
  }
  CoTaskMemFree(ppDevices);
}

#else

//
// ビデオデバイスの一覧を作る
//
void getCameraList(std::vector<std::string>& list)
{
  list.emplace_back("Camera 0");
  list.emplace_back("Camera 1");
  list.emplace_back("Camera 2");
  list.emplace_back("Camera 3");
}

#endif
