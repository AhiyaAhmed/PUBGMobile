#include "BotCharacter.h"
#include "BotAIController.h"
#include "AIController.h"
#include "BehaviorTree/BehaviorTree.h"
#include "Kismet/GameplayStatics.h"

ABotCharacter::ABotCharacter()
{
    // Bots auto-possess AI
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    AIControllerClass = ABotAIController::StaticClass();

    // Random name
    TArray<FString> BotNames = { "Bot_Alpha", "Bot_Bravo", "Bot_Charlie", "Bot_Delta",
        "Bot_Echo", "Bot_Foxtrot", "Bot_Golf", "Bot_Hotel", "Bot_India", "Bot_Juliet" };
    BotName = BotNames[FMath::RandRange(0, BotNames.Num() - 1)] + FString::FromInt(FMath::RandRange(1, 999));
}

void ABotCharacter::BeginPlay()
{
    Super::BeginPlay();

    BotController = Cast<ABotAIController>(GetController());
    if (BotController && BotBehaviorTree)
    {
        BotController->SetDifficulty((EBotDifficulty)BotDifficulty);
        BotController->RunBehaviorTree(BotBehaviorTree);
    }

    // Set random skin color (visual variety)
    // ...
}

void ABotCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void ABotCharacter::SetBotDifficulty(int32 Difficulty)
{
    BotDifficulty = FMath::Clamp(Difficulty, 0, 3);
    BotSkill = 0.25f + BotDifficulty * 0.25f;
    if (BotController)
    {
        BotController->SetDifficulty((EBotDifficulty)BotDifficulty);
    }
}

void ABotCharacter::SetBotName(FString Name)
{
    BotName = Name;
}

void ABotCharacter::OnDeath()
{
    Super::OnDeath();

    // Bot-specific death handling
    // Drop loot
    // Notify game mode
    if (APUBGGameMode* GM = Cast<APUBGGameMode>(GetWorld()->GetAuthGameMode()))
    {
        // GM->OnBotKilled(this);
    }
}
