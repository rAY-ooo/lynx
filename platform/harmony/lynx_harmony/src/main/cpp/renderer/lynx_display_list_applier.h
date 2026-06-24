// Copyright 2026 The Lynx Authors. All rights reserved.
// Licensed under the Apache License Version 2.0 that can be found in the
// LICENSE file in the root directory of this source tree.

#ifndef PLATFORM_HARMONY_LYNX_HARMONY_SRC_MAIN_CPP_RENDERER_LYNX_DISPLAY_LIST_APPLIER_H_
#define PLATFORM_HARMONY_LYNX_HARMONY_SRC_MAIN_CPP_RENDERER_LYNX_DISPLAY_LIST_APPLIER_H_

#include <native_drawing/drawing_canvas.h>

#include <memory>
#include <unordered_set>

#include "base/include/fml/memory/ref_counted.h"
#include "core/renderer/dom/fragment/display_list.h"
#include "platform/harmony/lynx_harmony/src/main/cpp/renderer/lynx_renderer_context.h"

namespace lynx {
namespace tasm {
namespace harmony {

class BackgroundDrawable;
class UIBase;

class LynxDisplayListApplier {
 public:
  explicit LynxDisplayListApplier(LynxRendererContext* context);
  ~LynxDisplayListApplier();

  void ApplyDisplayList(const DisplayList& display_list,
                        const std::shared_ptr<UIBase>& renderer_host,
                        OH_Drawing_Canvas* canvas);
  void Reset();

 private:
  void ProcessContentOperations(const DisplayList& display_list,
                                const std::shared_ptr<UIBase>& renderer_host,
                                OH_Drawing_Canvas* canvas);

  LynxRendererContext* context_{nullptr};
  std::unordered_set<int32_t> active_text_ids_;
  std::unique_ptr<BackgroundDrawable> fill_drawable_;
  std::unique_ptr<BackgroundDrawable> border_drawable_;
};

}  // namespace harmony
}  // namespace tasm
}  // namespace lynx

#endif  // PLATFORM_HARMONY_LYNX_HARMONY_SRC_MAIN_CPP_RENDERER_LYNX_DISPLAY_LIST_APPLIER_H_
