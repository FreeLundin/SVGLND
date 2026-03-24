#pragma once

#include "Modules/ModuleManager.h"

class FSVGLND_Module : public IModuleInterface
{
public:
    virtual void StartupModule() override;
    virtual void ShutdownModule() override;
};
