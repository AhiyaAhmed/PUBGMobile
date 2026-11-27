#include "AudioManager.h"
#include "Kismet/GameplayStatics.h"
#include "Components/AudioComponent.h"

AAudioManager::AAudioManager()
{
    PrimaryActorTick.bCanEverTick = false;

    MusicComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("MusicComponent"));
    MusicComponent->bAutoActivate = false;
}

void AAudioManager::BeginPlay()
{
    Super::BeginPlay();
}

void AAudioManager::PlayFootstep(FVector Location, float Volume)
{
    if (FootstepSound)
        UGameplayStatics::PlaySoundAtLocation(this, FootstepSound, Location, Volume);
}

void AAudioManager::PlayGunshot(FVector Location, USoundBase* Sound, float Volume)
{
    USoundBase* SoundToPlay = Sound ? Sound : GunshotSound;
    if (SoundToPlay)
        UGameplayStatics::PlaySoundAtLocation(this, SoundToPlay, Location, Volume);
}

void AAudioManager::PlayReload(USoundBase* Sound)
{
    USoundBase* SoundToPlay = Sound ? Sound : ReloadSound;
    if (SoundToPlay)
        UGameplayStatics::PlaySound2D(this, SoundToPlay);
}

void AAudioManager::PlayHitSound(FVector Location)
{
    if (HitSound)
        UGameplayStatics::PlaySoundAtLocation(this, HitSound, Location);
}

void AAudioManager::PlayDeathSound(FVector Location)
{
    if (DeathSound)
        UGameplayStatics::PlaySoundAtLocation(this, DeathSound, Location);
}

void AAudioManager::PlayGrenadeExplosion(FVector Location)
{
    if (ExplosionSound)
        UGameplayStatics::PlaySoundAtLocation(this, ExplosionSound, Location);
}

void AAudioManager::PlayVehicleSound(FVector Location, USoundBase* Sound)
{
    if (Sound)
        UGameplayStatics::PlaySoundAtLocation(this, Sound, Location);
}

void AAudioManager::PlayUISound(USoundBase* Sound)
{
    USoundBase* SoundToPlay = Sound ? Sound : UIClickSound;
    if (SoundToPlay)
        UGameplayStatics::PlaySound2D(this, SoundToPlay);
}

void AAudioManager::PlayMusic(USoundBase* Music, bool bLoop)
{
    USoundBase* MusicToPlay = Music ? Music : BackgroundMusic;
    if (MusicToPlay)
    {
        MusicComponent->SetSound(MusicToPlay);
        MusicComponent->bLooping = bLoop;
        MusicComponent->Play();
    }
}

void AAudioManager::StopMusic()
{
    MusicComponent->Stop();
}
