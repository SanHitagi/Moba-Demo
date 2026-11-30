// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"

#define CUSTOM_DEPTH_RED 250
#define CUSTOM_DEPTH_BLUE 251
#define CUSTOM_DEPTH_TAN 250

#define ECC_PROJECTILE ECollisionChannel::ECC_GameTraceChannel1;
#define ECC_TARGET ECollisionChannel::ECC_GameTraceChannel2;
#define ECC_EXCLUDE_PLAYER ECollisionChannel::ECC_GameTraceChannel3;