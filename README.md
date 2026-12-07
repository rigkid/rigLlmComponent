# rigLlmComponent

Local LLM request PODs: `CLlmModel` and `CLlmSession`. Data only. Speak `rig.llm.model` and
`rig.llm.session` (RigWorks draft schemas under `docs/contract/RigWorks/schemas/json/`).

| Component | Fields |
|-----------|--------|
| `CLlmModel` | `asset` (asset_ref entity), `modelId`, `targetArch` (hailo10h, cpu, gpu, vulkan, cuda), `contextTokens`, `maxTokens` |
| `CLlmSession` | `model` (entity), `backendPreference` (auto, hailo, cpu, gpu, vulkan, cuda), `temperature`, `topP`, `maxTokens`, `contextTokens` |

Code lives elsewhere: the **rigLlm** trunk defines the backend contract and chat plumbing, and leaf
packs (**rigLlama**, **rigColibri**) run engines. Live process state, message history, token
streams, and device handles stay out of the entity.

Architecture: [ai-lanes.md](../../docs/contract/ai-lanes.md).

## Style

Format first-party `src/` with clang-format before commit.

[API/docs](https://rigkid.github.io/rigLlmComponent/)
