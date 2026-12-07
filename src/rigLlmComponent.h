#pragma once

#include "core/pack/IPack.h"

namespace rigkit {

/**
 * @brief Local LLM request PODs. Data only.
 * @details Registers `CLlmModel` and `CLlmSession` (`rig.llm.model`, `rig.llm.session`). Does not
 * link llama.cpp, Vulkan, CUDA, or Hailo; the **rigLlm** trunk and its leaf backends read these
 * fields.
 */
class rigLlmComponent : public IPack {
  public:
	rigLlmComponent();
	bool init() override;
	void setup() override;
};

} // namespace rigkit
