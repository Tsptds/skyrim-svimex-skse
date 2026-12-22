#pragma once
#include "REX/REX.h"

namespace ModSettings{
    inline REX::TIniSetting<float> surfaceClampLevel{"MCM", "fClampSubmergeLevel", 0.7f};


    inline void ReadINI() {
        const auto ini = REX::FIniSettingStore::GetSingleton();
        ini->Init("Data/SKSE/Plugins/Svimex.ini", "Data/SKSE/Plugins/SvimexCustom.ini");
        ini->Load();
    }
}
