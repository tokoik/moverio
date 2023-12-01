///
/// メニューの描画クラスの実装
///
/// @file
/// @author Kohe Tokoi
/// @date November 15, 2022
///
#include "Menu.h"

//
// コンストラクタ
//
Menu::Menu(const Config& config) :
  defaults{ config },
  config{ config },
  model{ std::make_unique<GgSimpleObj>(config.model, true) },
  light{ std::make_unique<GgSimpleShader::LightBuffer>(config.light) },
  shader{ std::make_unique<GgSimpleShader>(config.shader) },
  device{ 0 }
{
#if defined(IMGUI_VERSION)
  //
  // ImGui の初期設定
  //

 // ファイルダイアログ (Native File Dialog Extended) を初期化する
  NFD_Init();

  // Dear ImGui の入力デバイス
  //io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // キーボードコントロールを使う
  //io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // ゲームパッドを使う

  // Dear ImGui のスタイル
  //ImGui::StyleColorsDark();                                 // 暗めのスタイル
  //ImGui::StyleColorsClassic();                              // 以前のスタイル

  // 日本語を表示できるメニューフォントを読み込む
  if (!ImGui::GetIO().Fonts->AddFontFromFileTTF(config.menuFont.c_str(), config.menuFontSize, nullptr,
    ImGui::GetIO().Fonts->GetGlyphRangesJapanese()))
  {
    // メニューフォントが読み込めなかったらエラーにする
    throw std::runtime_error("Cannot find any menu fonts.");
  }
#endif
}

//
// デストラクタ
//
Menu::~Menu()
{
}

//
// ファイルパスを取得する
//
bool Menu::getFilePath(std::string& path, const nfdfilteritem_t* filter)
{
  // ファイルダイアログから得るパス
  nfdchar_t* filepath{ nullptr };

  // ファイルダイアログを開く
  if (NFD_OpenDialog(&filepath, filter, 1, nullptr) == NFD_OKAY)
  {
    path = TCharToUtf8(filepath);
    return true;
  }

  return false;
}

//
// 描画する
//
void Menu::show()
{
#if defined(IMGUI_VERSION)
  //
  // ImGui によるユーザインタフェース
  //

  // ImGui のフレームを準備する
  ImGui::NewFrame();

  // メニューの表示位置を決定する
  ImGui::SetNextWindowPos(ImVec2(4, 4), ImGuiCond_Once);
  //ImGui::SetNextWindowSize(ImVec2(320, 98), ImGuiCond_Once);

  // メニュー表示開始
  ImGui::Begin(u8"コントロールパネル");

  // 光源
  if (ImGui::SliderFloat3(u8"光源位置", config.light.position.data(), -10.0f, 10.0f, "%.2f"))
    light->loadPosition(config.light.position);
  if (ImGui::ColorEdit3(u8"光源色", config.light.diffuse.data(), ImGuiColorEditFlags_Float))
    light->loadDiffuse(config.light.diffuse);

  //　以下は「開始」ボタンで反映
  ImGui::Separator();
  ImGui::Text("%s", u8"以下の変更は [開始] で反映します");

  // バックエンドを選択する
  if (ImGui::BeginCombo(u8"バックエンド", capture.getApiName().c_str()))
  {
    // すべてのバックエンドについて
    for (const auto& [api, name] : capture.getApiList())
    {
      // 設定を（それが現在の設定ならハイライトして）コンボボックスに表示する
      if (ImGui::Selectable(name.c_str(), capture.getApi() == api))
      {
        // 表示した設定が選択されていたらそれを現在の選択とする
        capture.selectApi(api);

        // この選択を次にコンボボックスを開いたときのデフォルトにしておく
        ImGui::SetItemDefaultFocus();
      }
    }
    ImGui::EndCombo();
  }

  // コーデックを選択する
  if (ImGui::BeginCombo(u8"コーデック", capture.getCodecString().c_str()))
  {
    // すべてのコーデックについて
    for (int i = 0; i < static_cast<int>(capture.getCodecList().size()); ++i)
    {
      // 設定を（それが現在の設定ならハイライトして）コンボボックスに表示する
      const auto& codec{ capture.getCodecList()[i] };
      if (ImGui::Selectable(capture.getCodecString(codec).c_str(), capture.compareCodec(codec)))
      {
        // 表示した設定が選択されていたらそれを現在の選択とする
        capture.selectCodec(i);

        // この選択を次にコンボボックスを開いたときのデフォルトにしておく
        ImGui::SetItemDefaultFocus();
      }
    }
    ImGui::EndCombo();
  }

  // デバイスが存在すれば
  if (capture.getDeviceList().size() > 0)
  {
    // デバイスの選択コンボボックス
    if (ImGui::BeginCombo(u8"カメラ", capture.getDeviceName().c_str()))
    {
      // すべてのデバイスについて
      for (int device = 0; device < static_cast<int>(capture.getDeviceList().size()); ++device)
      {
        // 設定を（それが現在の設定ならハイライトして）コンボボックスに表示する
        if (ImGui::Selectable(capture.getDeviceList()[device].c_str(), capture.getDevice() == device))
        {
          // 表示した設定が選択されていたらそれを現在の選択とする
          capture.selectDevice(device);

          // この選択を次にコンボボックスを開いたときのデフォルトにしておく
          ImGui::SetItemDefaultFocus();
        }
      }
      ImGui::EndCombo();
    }
  }
  else
  {
    // 使えるデバイスがない
    ImGui::TextColored(ImVec4(1.0f, 0.2f, 0.0f, 1.0f), "%s", u8"デバイスが見つかりません");
  }

  // デバイス設定の変更
  //if (ImGui::Button(u8"開始")) capture.start();

  // メニュー表示終了
  ImGui::End();

  // ImGui のフレームに描画する
  ImGui::Render();
#endif
}
