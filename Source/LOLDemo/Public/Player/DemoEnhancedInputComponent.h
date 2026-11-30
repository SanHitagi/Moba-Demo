// LOL Demo by lan 2026

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputComponent.h"
#include "InputConfig.h"
#include "DemoEnhancedInputComponent.generated.h"


struct FDemoInputAction;

UCLASS()
class LOLDEMO_API UDemoEnhancedInputComponent : public UEnhancedInputComponent
{
	GENERATED_BODY()
public:
	template<class UserClass , typename PressedFuncType , typename ReleasedFuncType , typename HeldFuncType >
	void BindAbilityAction(const UInputConfig* InputConfig , UserClass* User, const PressedFuncType PressedFunc , 
		const ReleasedFuncType ReleasedFunc , const HeldFuncType HeldFunc);
};

template <class UserClass, typename PressedFuncType, typename ReleasedFuncType, typename HeldFuncType>
void UDemoEnhancedInputComponent::BindAbilityAction(const UInputConfig* InputConfig, UserClass* User,
	const PressedFuncType PressedFunc, const ReleasedFuncType ReleasedFunc, const HeldFuncType HeldFunc)
{
	if(InputConfig)
	{
		for (const FDemoInputAction& Action : InputConfig->InputActions)
		{
			if (Action.InputAction && Action.InputTag.IsValid())
			{
				if (PressedFunc)
				{
					//把 InputAction 绑定到回调函数
					BindAction(Action.InputAction, ETriggerEvent::Started , User , PressedFunc , Action.InputTag);
				}
				if (ReleasedFunc)
				{
					//把 InputAction 绑定到回调函数
					BindAction(Action.InputAction, ETriggerEvent::Completed , User , ReleasedFunc , Action.InputTag);
				}
				if (HeldFunc)
				{
					//把 InputAction 绑定到回调函数
					BindAction(Action.InputAction, ETriggerEvent::Triggered , User , HeldFunc , Action.InputTag);
				}
			}
		}
	}
}
