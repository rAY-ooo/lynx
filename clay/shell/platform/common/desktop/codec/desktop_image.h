// Copyright 2025 The Lynx Authors. All rights reserved.
// Licensed under the Apache License Version 2.0 that can be found in the
// LICENSE file in the root directory of this source tree.
#ifndef CLAY_SHELL_PLATFORM_COMMON_DESKTOP_CODEC_DESKTOP_IMAGE_H_
#define CLAY_SHELL_PLATFORM_COMMON_DESKTOP_CODEC_DESKTOP_IMAGE_H_

#include <memory>
#include <tuple>

#include "clay/gfx/image/image_info.h"
#include "clay/gfx/image/platform_image.h"
#include "clay/gfx/rendering_backend.h"
#include "clay/gfx/shared_image/shared_image_sink.h"
#include "skity/codec/codec.hpp"
namespace clay {
class DesktopImage : public PlatformImage {
 public:
  explicit DesktopImage(std::shared_ptr<skity::Codec> codec);
  ~DesktopImage() override;
  // PlatformImage implementation
  int GetWidth() override;
  int GetHeight() override;
  std::shared_ptr<skity::Pixmap> ToBitmap() override;
  bool IsAnimated() override;
  std::unique_ptr<PlatformImageAnimation> CreateAnimation() override;

 private:
  int width_;
  int height_;
  bool is_animated_;
  std::shared_ptr<skity::Codec> codec_;
  std::shared_ptr<skity::Pixmap> current_pixmap_;
  std::shared_ptr<skity::MultiFrameDecoder> decoder_;
};
}  // namespace clay
#endif  // CLAY_SHELL_PLATFORM_COMMON_DESKTOP_CODEC_DESKTOP_IMAGE_H_
