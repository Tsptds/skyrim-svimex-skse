#include "Swimming.h"

#include "Config.h"
#include "Util.hpp"

namespace Swimming
{
    bool IsSwimming(RE::Actor *a_actor)
    {
        if (!a_actor) return false;

        auto as = a_actor->AsActorState();
        return as && as->IsSwimming();
    }

    void ToggleDive(RE::Actor *a_actor)
    {
        auto *cell = a_actor->GetParentCell();
        if (!cell) return;

        const RE::NiPoint3 pos = a_actor->GetPosition();

        // Early Depth check
        const float submerge = a_actor->GetSubmergeLevel(pos.z, cell);
        if (submerge <= Config::kResurfaceSubmergeThreshold) return;

        g_isUnderwater = true;
        // INFO("Dive toggled -> underwater={}", g_isUnderwater);
    }

    void OnUpdate(RE::Actor *a_actor, float a_delta)
    {
        using st = RE::hkpCharacterStateType;
        using cf = RE::CHARACTER_FLAGS;

        if (!a_actor) return;

        // Show the submerge tutorial on the not-swimming -> swimming transition.
        // Checked before the early returns below so the transition can't be missed.
        static bool wasSwimming = false;
        const bool swimming = IsSwimming(a_actor);
        if (swimming && !wasSwimming) Util::ShowSubmergeTutorial();
        wasSwimming = swimming;

        if (a_actor->IsAnimationDriven())
        {
            g_isUnderwater = false;
            return;
        }

        bool enterState;
        a_actor->GetGraphVariableBool("bSvimex_InEnterState", enterState);

        // if (a_actor->IsAllowRotation() && !enterState)
        // {
        //     g_isUnderwater = false;
        //     return;
        // }

        auto *ctrl = a_actor->GetCharController();
        if (!ctrl) return;

        if (ctrl->flags.any(cf::kNoSim))
        {
            g_isUnderwater = false;
            return;
        }

        auto *cell = a_actor->GetParentCell();
        if (!cell) return;

        const RE::NiPoint3 pos = a_actor->GetPosition();
        const float submerge = a_actor->GetSubmergeLevel(pos.z, cell);

        if (Config::IsDivingSkipUpdate)
        {
            // bool enterState;
            // a_actor->GetGraphVariableBool("bSvimex_InEnterState", enterState);

            if (!enterState) Config::IsDivingSkipUpdate = false;

            return;
        }

        if (submerge <= 0)
        {
            return;
        }

        // Depth check, submerge: 0-1
        if (g_isUnderwater && submerge <= Config::kResurfaceSubmergeThreshold)
        {
            g_isUnderwater = false;
            // INFO("Auto-resurface at submerge={:.2f}", submerge);
        }

        bool wantSubmerge;
        a_actor->GetGraphVariableBool("bSvimex_WantSubmerge", wantSubmerge);
        if (g_isUnderwater) return;

        // Drifting - floating fix, water inertia compatibility
        if (ctrl->flags.any(cf::kSupport, cf::kHasPotentialSupportManifold))
        {
            if (submerge < Config::kDiveSubmergeThreshold) return;
        }
        else
        {
            // if (submerge >= 0.2)
            // {
            //     using st = RE::hkpCharacterStateType;
            //     if (ctrl->context.currentState == st::kInAir)
            //     {
            //         g_isUnderwater = true;
            //         return;
            //     }
            // }

            if (ctrl->context.currentState == st::kInAir && ctrl->wantState == st::kSwimming)
            {
                g_isUnderwater = true;
                Config::IsDivingSkipUpdate = true;
                return;
            }
        }

        if (!IsSwimming(a_actor)) return;

        float waterZ;
        if (cell->GetWaterHeight(pos, waterZ))
        {
            const float depth = waterZ - pos.z;
            const float actorHeight = (submerge > 0.0f && submerge < 1.0f && depth > 0.0f) ? depth / submerge : 128.0f;
            const float targetZ = waterZ - actorHeight * ModSettings::surfaceClampLevel.GetValue();
            const float signedDiff = targetZ - pos.z;  // diff to supposed swimming Z, not water surface
            {
                // Submerge start
                // bool wantSubmerge;
                // if (a_actor->GetGraphVariableBool("bSvimex_WantSubmerge", wantSubmerge) && wantSubmerge)
                if (wantSubmerge)
                {
                    RE::hkVector4 hkPos;
                    ctrl->GetPositionImpl(hkPos, false);
                    const float stepZ = Config::kSubmergeSpeed * a_delta;
                    hkPos.quad.m128_f32[2] -= stepZ / 69.99125f;

                    ctrl->SetPositionImpl(hkPos, false, false);

                    if (submerge >= 1.0f) g_isUnderwater = true;

                    return;
                }
            }

            // Clamp to water surface
            const float alpha = 1.0f - std::exp(-Config::kSurfaceLerpSpeed * a_delta);
            const float easedZ = pos.z + signedDiff * alpha;

            // RE::hkVector4 vel;
            // ctrl->GetLinearVelocityImpl(vel);
            // vel.quad.m128_f32[2] = 5;
            // ctrl->SetLinearVelocityImpl(vel);

            RE::hkVector4 hkPos;
            ctrl->GetPositionImpl(hkPos, false);
            hkPos.quad.m128_f32[2] = easedZ / 69.99125f;
            ctrl->SetPositionImpl(hkPos, true, false);
        }
    }
}