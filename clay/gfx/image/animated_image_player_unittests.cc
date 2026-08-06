// Copyright 2026 The Lynx Authors. All rights reserved.
// Licensed under the Apache License Version 2.0 that can be found in the
// LICENSE file in the root directory of this source tree.

#include <memory>
#include <vector>

#include "base/include/fml/message_loop.h"
#include "clay/gfx/image/animated_image_player.h"
#include "third_party/googletest/googletest/include/gtest/gtest.h"

namespace clay {
namespace {

struct AnimationState {
  bool playing = false;
  bool paused = false;
  int loop_count = 0;
};

class FakePlatformImageAnimation final : public PlatformImageAnimation {
 public:
  explicit FakePlatformImageAnimation(std::shared_ptr<AnimationState> state)
      : state_(std::move(state)) {}

  int64_t GetDuration() override { return 100; }
  std::shared_ptr<skity::Pixmap> ToBitmap() override { return nullptr; }
  bool DrawFrame() override { return state_->playing; }

  void SetAutoPlay(bool auto_play) override {
    state_->playing = auto_play;
    state_->paused = false;
  }

  void SetLoopCount(int loop_count) override {
    state_->loop_count = loop_count;
  }

  void StartAnimation() override {
    state_->playing = true;
    state_->paused = false;
  }

  void StopAnimation() override {
    state_->playing = false;
    state_->paused = false;
  }

  void PauseAnimation() override {
    state_->playing = false;
    state_->paused = true;
  }

  void ResumeAnimation() override {
    state_->playing = true;
    state_->paused = false;
  }

 private:
  std::shared_ptr<AnimationState> state_;
};

class FakePlatformImage final : public PlatformImage {
 public:
  int GetWidth() override { return 100; }
  int GetHeight() override { return 100; }
  std::shared_ptr<skity::Pixmap> ToBitmap() override { return nullptr; }
  bool IsAnimated() override { return true; }

  std::unique_ptr<PlatformImageAnimation> CreateAnimation() override {
    auto state = std::make_shared<AnimationState>();
    animation_states.push_back(state);
    return std::make_unique<FakePlatformImageAnimation>(std::move(state));
  }

  std::vector<std::shared_ptr<AnimationState>> animation_states;
};

TEST(AnimatedImagePlayerTest, SharedResourceCreatesIndependentPlayers) {
  fml::MessageLoop::EnsureInitializedForCurrentThread();
  auto platform_image = std::make_shared<FakePlatformImage>();
  auto task_runner = fml::MessageLoop::GetCurrent().GetTaskRunner();
  AnimatedImagePlayer first(
      platform_image->CreateAnimation(), task_runner, [] {},
      [] { return false; });
  AnimatedImagePlayer second(
      platform_image->CreateAnimation(), task_runner, [] {},
      [] { return false; });

  ASSERT_EQ(platform_image->animation_states.size(), 2u);
  first.SetAutoPlay(true);
  second.SetAutoPlay(true);
  EXPECT_TRUE(platform_image->animation_states[0]->playing);
  EXPECT_TRUE(platform_image->animation_states[1]->playing);

  first.PauseAnimation();
  EXPECT_TRUE(platform_image->animation_states[0]->paused);
  EXPECT_FALSE(platform_image->animation_states[0]->playing);
  EXPECT_TRUE(platform_image->animation_states[1]->playing);

  second.SetLoopCount(3);
  EXPECT_EQ(platform_image->animation_states[0]->loop_count, 0);
  EXPECT_EQ(platform_image->animation_states[1]->loop_count, 3);

  first.ResumeAnimation();
  second.StopAnimation();
  EXPECT_TRUE(platform_image->animation_states[0]->playing);
  EXPECT_FALSE(platform_image->animation_states[1]->playing);
}

TEST(AnimatedImagePlayerTest, AutoplayStateIsIndependent) {
  fml::MessageLoop::EnsureInitializedForCurrentThread();
  auto platform_image = std::make_shared<FakePlatformImage>();
  auto task_runner = fml::MessageLoop::GetCurrent().GetTaskRunner();
  AnimatedImagePlayer first(
      platform_image->CreateAnimation(), task_runner, [] {},
      [] { return false; });
  AnimatedImagePlayer second(
      platform_image->CreateAnimation(), task_runner, [] {},
      [] { return false; });

  first.SetAutoPlay(true);
  second.SetAutoPlay(false);

  EXPECT_TRUE(platform_image->animation_states[0]->playing);
  EXPECT_FALSE(platform_image->animation_states[1]->playing);
}

}  // namespace
}  // namespace clay
