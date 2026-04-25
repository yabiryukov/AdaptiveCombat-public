#include "ACCharacter.h"
#include "TimerManager.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/PlayerController.h"
#include "ACEnemyCharacter.h"
#include "Engine/DamageEvents.h"
#include "Engine/World.h"
#include "Engine/EngineTypes.h"
#include "DrawDebugHelpers.h"
#include "ACGameMode.h"
#include "ACGameState.h"
#include "Components/CapsuleComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraComponent.h"
#include "Components/InputComponent.h"

AACCharacter::AACCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    bReplicates = true;
    
    MaxHealth = 100.0f;
    CurrentHealth = MaxHealth;
    
    FireDamage = 25.0f;
    FireRange = 2000.0f;
    
    bIsDead = false;
}


void AACCharacter::BeginPlay()
{
    Super::BeginPlay();

    if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
    {
        if (ULocalPlayer* LocalPlayer = PlayerController->GetLocalPlayer())
        {
            if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
                LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
            {
                if (DefaultMappingContext)
                {
                    Subsystem->AddMappingContext(DefaultMappingContext, 0);
                }
            }
        }
    }
    
    if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
    {
        if (PlayerController->IsLocalController() && PlayerHUDClass)
        {
            PlayerHUD = CreateWidget<UUserWidget>(PlayerController, PlayerHUDClass);

            if (PlayerHUD)
            {
                PlayerHUD->AddToViewport();
            }
        }
    }
    
    CurrentHealth = MaxHealth;
}


void AACCharacter::OnRep_CurrentHealth()
{
    if (IsDead())
    {
        HandleDeath();
    }
}


void AACCharacter::HandleDeath()
{
    if (bIsDead)
    {
        return;
    }

    bIsDead = true;
    UpdateDeathState();

    DisableInput(nullptr);

    if (HasAuthority())
    {
        if (AACGameMode* GameMode = GetWorld()->GetAuthGameMode<AACGameMode>())
        {
            if (GameMode->AreAllPlayersDead())
            {
                GameMode->EndMatch(false);
            }
        }

        if (GetCharacterMovement())
        {
            GetCharacterMovement()->DisableMovement();
        }

        bool bCanRespawn = true;

        if (const AACGameState* ACGameState = GetWorld()->GetGameState<AACGameState>())
        {
            if (ACGameState->GetMatchState() != EACMatchState::InProgress)
            {
                bCanRespawn = false;
            }
        }

        if (bCanRespawn)
        {
            GetWorldTimerManager().SetTimer(
                RespawnTimerHandle,
                this,
                &AACCharacter::RespawnCharacter,
                3.0f,
                false
            );
        }
    }
}


void AACCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}


void AACCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
    {
        if (MoveAction)
        {
            EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AACCharacter::Move);
        }

        if (LookAction)
        {
            EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AACCharacter::Look);
        }

        if (JumpAction)
        {
            EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
            EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
        }
        
        if (FireAction)
        {
            EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Started, this, &AACCharacter::Fire);
        }
    }
}


float AACCharacter::GetCurrentHealth() const
{
    return CurrentHealth;
}


float AACCharacter::GetMaxHealth() const
{
    return MaxHealth;
}


bool AACCharacter::IsDead() const
{
    return CurrentHealth <= 0.0f;
}


float AACCharacter::TakeDamage(
    float DamageAmount,
    FDamageEvent const& DamageEvent,
    AController* EventInstigator,
    AActor* DamageCauser)
{
    if (DamageAmount <= 0.0f || IsDead())
    {
        return 0.0f;
    }

    const float ActualDamage = FMath::Min(CurrentHealth, DamageAmount);
    CurrentHealth -= ActualDamage;

    if (IsDead())
    {
        HandleDeath();
    }

    return ActualDamage;
}


void AACCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(AACCharacter, CurrentHealth);
    DOREPLIFETIME(AACCharacter, bIsDead);
}


void AACCharacter::RespawnCharacter()
{
    bIsDead = false;
    UpdateDeathState();
    
    CurrentHealth = MaxHealth;

    if (GetCharacterMovement())
    {
        GetCharacterMovement()->SetMovementMode(MOVE_Walking);
    }

    EnableInput(nullptr);
}


void AACCharacter::Move(const FInputActionValue& Value)
{
    const FVector2D MovementVector = Value.Get<FVector2D>();

    if (Controller == nullptr)
    {
        return;
    }

    const FRotator Rotation = Controller->GetControlRotation();
    const FRotator YawRotation(0.0f, Rotation.Yaw, 0.0f);

    const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
    const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

    AddMovementInput(ForwardDirection, MovementVector.Y);
    AddMovementInput(RightDirection, MovementVector.X);
}


void AACCharacter::Look(const FInputActionValue& Value)
{
    const FVector2D LookAxisVector = Value.Get<FVector2D>();

    if (Controller == nullptr)
    {
        return;
    }

    AddControllerYawInput(LookAxisVector.X);
    AddControllerPitchInput(LookAxisVector.Y);
}


void AACCharacter::Fire()
{
    if (IsDead())
    {
        return;
    }

    if (const AACGameState* ACGameState = GetWorld()->GetGameState<AACGameState>())
    {
        if (ACGameState->GetMatchState() != EACMatchState::InProgress)
        {
            return;
        }
    }

    ServerFire();
}


void AACCharacter::ServerFire_Implementation()
{
    if (IsDead())
    {
        return;
    }

    if (const AACGameState* ACGameState = GetWorld()->GetGameState<AACGameState>())
    {
        if (ACGameState->GetMatchState() != EACMatchState::InProgress)
        {
            return;
        }
    }

    if (!Controller)
    {
        return;
    }

    FVector ViewLocation;
    FRotator ViewRotation;
    Controller->GetPlayerViewPoint(ViewLocation, ViewRotation);

    const FVector AimStart = ViewLocation;
    const FVector AimEnd = AimStart + ViewRotation.Vector() * FireRange;

    FHitResult AimHitResult;
    FCollisionQueryParams AimQueryParams;
    AimQueryParams.AddIgnoredActor(this);

    const bool bAimHit = GetWorld()->LineTraceSingleByChannel(
        AimHitResult,
        AimStart,
        AimEnd,
        ECC_Visibility,
        AimQueryParams
    );

    const FVector TargetPoint = bAimHit ? AimHitResult.ImpactPoint : AimEnd;

    const FVector TraceStart = AimStart;

    MulticastShowTracer(TraceStart, TargetPoint);
    
    FHitResult ShotHitResult;
    FCollisionQueryParams ShotQueryParams;
    ShotQueryParams.AddIgnoredActor(this);

    const bool bShotHit = GetWorld()->LineTraceSingleByChannel(
        ShotHitResult,
        TraceStart,
        TargetPoint,
        ECC_Visibility,
        ShotQueryParams
    );

    if (bShotHit)
    {
        if (AACEnemyCharacter* Enemy = Cast<AACEnemyCharacter>(ShotHitResult.GetActor()))
        {
            Enemy->TakeDamage(FireDamage, FDamageEvent(), GetController(), this);
        }
    }
}


void AACCharacter::OnRep_IsDead()
{
    UpdateDeathState();
}


void AACCharacter::UpdateDeathState()
{
    if (bIsDead)
    {
        if (GetMesh())
        {
            GetMesh()->SetVisibility(false, true);
        }

        GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);

        if (GetCharacterMovement())
        {
            GetCharacterMovement()->DisableMovement();
        }
    }
    else
    {
        if (GetMesh())
        {
            GetMesh()->SetVisibility(true, true);
        }

        GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

        if (GetCharacterMovement())
        {
            GetCharacterMovement()->SetMovementMode(MOVE_Walking);
        }
    }
}


void AACCharacter::MulticastShowTracer_Implementation(const FVector& TraceStart, const FVector& TraceEnd)
{
    ShowTracer(TraceStart, TraceEnd);
}


void AACCharacter::ShowTracer(const FVector& TraceStart, const FVector& TraceEnd)
{
    if (!BulletTracerEffect)
    {
        return;
    }

    UNiagaraComponent* NiagaraComp = UNiagaraFunctionLibrary::SpawnSystemAtLocation(
        GetWorld(),
        BulletTracerEffect,
        FVector::ZeroVector,
        FRotator::ZeroRotator,
        FVector(1.0f),
        true,
        true,
        ENCPoolMethod::None,
        false
    );

    if (NiagaraComp)
    {
        NiagaraComp->SetVariableVec3(TEXT("User.TraceStart"), TraceStart);
        NiagaraComp->SetVariableVec3(TEXT("User.TraceEnd"), TraceEnd);
        NiagaraComp->Activate(true);
    }
}


FVector AACCharacter::GetTracerStartLocation() const
{
    if (GetMesh())
    {
        return GetMesh()->GetComponentLocation() + GetActorForwardVector() * 45.0f + FVector(0.0f, 0.0f, 150.0f);
    }

    return GetActorLocation() + GetActorForwardVector() * 100.0f + FVector(0.0f, 0.0f, 50.0f);
}
