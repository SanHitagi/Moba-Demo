// LOL Demo by lan 2026


#include "Player/InputConfig.h"

const UInputAction* UInputConfig::FindInputActionForTag(const FGameplayTag& Tag, bool bLogNotFound) const
{
	for (const FDemoInputAction& InputAction : InputActions)
	{
		if (InputAction.InputTag == Tag) return InputAction.InputAction;
	}
	return nullptr;
}
