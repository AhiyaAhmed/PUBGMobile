#include "VFXManager.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"

AVFXManager::AVFXManager()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AVFXManager::BeginPlay()
{
    Super::BeginPlay();
}

void AVFXManager::SpawnMuzzleFlash(FVector Location, FRotator Rotation)
{
    if (MuzzleFlashFX)
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), MuzzleFlashFX, Location, Rotation);
}

void AVFXManager::SpawnBloodSplatter(FVector Location, FRotator Rotation)
{
    if (BloodSplatterFX)
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), BloodSplatterFX, Location, Rotation);
}

void AVFXManager::SpawnExplosion(FVector Location)
{
    if (ExplosionFX)
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), ExplosionFX, Location);
}

void AVFXManager::SpawnSmokeGrenade(FVector Location)
{
    if (SmokeGrenadeFX)
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), SmokeGrenadeFX, Location);
}

void AVFXManager::SpawnBulletTracer(FVector Start, FVector End)
{
    if (BulletTracerFX)
    {
        UNiagaraComponent* Tracer = UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), BulletTracerFX, Start);
        if (Tracer)
        {
            Tracer->SetVectorParameter("EndPosition", End);
        }
    }
}

void AVFXManager::SpawnShellEject(FVector Location, FRotator Rotation)
{
    if (ShellEjectFX)
        UNiagaraFunctionLibrary::SpawnSystemAtLocation(GetWorld(), ShellEjectFX, Location, Rotation);
}
