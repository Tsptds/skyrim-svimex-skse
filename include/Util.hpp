#pragma once
#include "ModSettings.h"

namespace Util
{
    inline RE::BGSMessage *g_submergeTutorial = nullptr;

    inline void CacheForms()
    {
        if (auto dh = RE::TESDataHandler::GetSingleton())
        {
            g_submergeTutorial = dh->LookupForm<RE::BGSMessage>(0x1, "SwimmingExtensions.esp");
        }
        if (!g_submergeTutorial) WARN("Submerge tutorial message not found in SwimmingExtensions.esp");
    }

    inline void ShowSubmergeTutorial()
    {
        if (g_submergeTutorial) RE::TutorialMenu::OpenMenu(g_submergeTutorial);
    }

    inline float GetSurfaceZOffset() { return -128.f * ModSettings::surfaceClampLevel; }
}