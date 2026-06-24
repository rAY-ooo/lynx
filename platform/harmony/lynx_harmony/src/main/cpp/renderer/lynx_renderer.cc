// Copyright 2026 The Lynx Authors. All rights reserved.
// Licensed under the Apache License Version 2.0 that can be found in the
// LICENSE file in the root directory of this source tree.

#include "platform/harmony/lynx_harmony/src/main/cpp/renderer/lynx_renderer.h"

#include <utility>

namespace lynx {
namespace tasm {
namespace harmony {

LynxRenderer::LynxRenderer(std::shared_ptr<LynxRendererContext> context,
                           int32_t sign)
    : context_(std::move(context)), sign_(sign) {}

LynxRenderer::~LynxRenderer() {
  if (display_list_applier_) {
    display_list_applier_->Reset();
  }
}

void LynxRenderer::UpdateDisplayList(DisplayList&& display_list) {
  if (display_list.GetContentItemsSize() == 0) {
    return;
  }
  display_list_ = std::move(display_list);
  if (!display_list_applier_) {
    display_list_applier_ =
        std::make_unique<LynxDisplayListApplier>(context_.get());
  }
}

void LynxRenderer::Draw(OH_Drawing_Canvas* canvas,
                        const std::shared_ptr<UIBase>& host) {
  if (canvas == nullptr || host == nullptr || !display_list_applier_ ||
      display_list_.GetContentItemsSize() == 0) {
    return;
  }
  display_list_applier_->ApplyDisplayList(display_list_, host, canvas);
}

}  // namespace harmony
}  // namespace tasm
}  // namespace lynx
