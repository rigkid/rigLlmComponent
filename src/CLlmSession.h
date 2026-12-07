#pragma once

#include <entt/entt.hpp>
#include <vector>

#include "ecs/PropertyReflection.h"

namespace rigkit {
namespace ecs {

/**
 * @brief Sampling and backend request for one chat session. Speaks `rig.llm.session`.
 * @details `model` points at an entity holding `CLlmModel`. `backendPreference` asks; the
 * backend pack answers with the backend that actually ran (see `LlmBackendStatus` in
 * **rigLlm**). The message history is not stored here: it is per-call data owned by the host
 * or app, not an entity field.
 */
struct CLlmSession {
	enum class BackendPreference : int {
		Auto = 0,
		Hailo = 1,
		Cpu = 2,
		Gpu = 3,
		Vulkan = 4,
		Cuda = 5
	};

	entt::entity model{entt::null};
	BackendPreference backendPreference = BackendPreference::Auto;
	float temperature = 0.7f;
	float topP = 0.95f;
	int maxTokens = 1024;
	int contextTokens = 4096;

	std::vector<sProp> GetProperties() {
		static const char* const kPref[] = {"auto", "hailo", "cpu", "gpu", "vulkan", "cuda"};
		return {{0, "backendPreference", EPT_ENUM, reinterpret_cast<int*>(&backendPreference),
				 kPref, 6},
				{1, "temperature", EPT_FLOAT, &temperature},
				{2, "topP", EPT_FLOAT, &topP},
				{3, "maxTokens", EPT_INT, &maxTokens},
				{4, "contextTokens", EPT_INT, &contextTokens}};
	}
};

} // namespace ecs
} // namespace rigkit
