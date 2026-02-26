// Copyright (c) Raja Haris Nauman. All Rights Reserved.
// Original implementation: Raja Haris Nauman
// UE5.x compatibility updates and maintenance: Ebrahim Mottaghi Rezaei
// https://www.linkedin.com/in/ebrahim-mr/

#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

class FMazesModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};
