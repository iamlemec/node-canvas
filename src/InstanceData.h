#pragma once

#include <napi.h>
#include <freetype/freetype.h>
#include "FontFaceSet.h"
#ifdef _WIN32
#include "FontManagerWindows.h"
using PlatformFontManager = FontManagerWindows;
#elif __APPLE__
#include "FontManagerMacos.h"
using PlatformFontManager = FontManagerMacos;
#else
// Linux, the BSDs, and other Unixes that use FontConfig.
#include "FontManagerLinux.h"
using PlatformFontManager = FontManagerLinux;
#endif

// Declared (but not defined) by lunasvg: the pointer it hands back to the
// callbacks that render text in SVGs. See loadSVGFromBuffer in Image.cc.
namespace lunasvg { struct GraphicsClosure; }
struct InstanceData;
struct lunasvg::GraphicsClosure {
  InstanceData* instance;
};

struct InstanceData {
  Napi::FunctionReference CanvasCtor;
  Napi::FunctionReference CanvasGradientCtor;
  Napi::FunctionReference DOMMatrixCtor;
  Napi::FunctionReference ImageCtor;
  Napi::FunctionReference parseFont;
  Napi::FunctionReference Context2dCtor;
  Napi::FunctionReference ImageDataCtor;
  Napi::FunctionReference CanvasPatternCtor;
  Napi::FunctionReference FontFaceCtor;
  Napi::ObjectReference jsFontSet;
  FontFaceSet* cppFontSet;
  FT_Library ft;
  PlatformFontManager fontManager;
  lunasvg::GraphicsClosure svgClosure{this};

  InstanceData() {
    FT_Init_FreeType(&ft);
  }

  ~InstanceData() {
    FT_Done_FreeType(ft);
  }
};
