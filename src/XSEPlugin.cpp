#include "hook.h"

// constexpr auto kTrampolineSize = 14;

void MessageHandler(SKSE::MessagingInterface::Message *a_msg)
{
    switch (a_msg->type)
    {
    case SKSE::MessagingInterface::kDataLoaded:
        // hooks::animEventHandler::Register(false, true);
        hooks::OnMeleeHitHook::install();
        // hooks::InputEventHandler::SinkEventHandlers();
        break;

    case SKSE::MessagingInterface::kPostPostLoad:
        // hooks::OnMeleeHitHook::GetSingleton()->init();
        break;

    default:

        break;
    }
}

void Init()
{
    hooks::OnMeleeHitHook::install_pluginListener();
    auto messaging = SKSE::GetMessagingInterface();
    messaging->RegisterListener("SKSE", MessageHandler);
}

void Load([[maybe_unused]] bool VR)
{
    // hooks::OnMeleeHitHook::install_protected();
}

void onSKSEInit()
{
    // const auto papyrus = SKSE::GetPapyrusInterface();
    // papyrus->Register(hooks::OnMeleeHitHook::BindPapyrusFunctions);
}

void PreLoad()
{
}