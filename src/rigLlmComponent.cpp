#include "rigLlmComponent.h"

#include "core/RigKitEngine.h"
#include "core/pack/PackRegistry.h"
#include "ecs/MEcs.h"
#include "CLlmModel.h"
#include "CLlmSession.h"

#include <spdlog/spdlog.h>

namespace rigkit {

rigLlmComponent::rigLlmComponent() : IPack("rigLlmComponent") {}

bool rigLlmComponent::init() {
	spdlog::info("[rigLlmComponent] init (data-only)");
	return true;
}

void rigLlmComponent::setup() {
	auto* engine = getEngine();
	if (!engine) {
		return;
	}
	auto* ecs = engine->getECSManager();
	if (!ecs) {
		return;
	}

	ecs->registerComponent<ecs::CLlmModel>("LlmModel", true);
	ecs->registerComponent<ecs::CLlmSession>("LlmSession", true);
	spdlog::info("[rigLlmComponent] announced LLM PODs");
}

} // namespace rigkit

namespace {
struct rigLlmComponentRegistrar {
	rigLlmComponentRegistrar() {
		rigkit::PackRegistry::instance().addFactory("rigLlmComponent", []() {
			return std::shared_ptr<rigkit::IPack>(std::make_shared<rigkit::rigLlmComponent>());
		});
	}
};
static rigLlmComponentRegistrar rigLlmComponent_auto_reg;
} // namespace
