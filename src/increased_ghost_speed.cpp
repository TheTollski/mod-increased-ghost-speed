#include "Config.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Unit.h"

namespace
{
float GetGhostSpeedRate()
{
    float rate = sConfigMgr->GetOption<float>("IncreasedGhostSpeed.Rate", 1.5f);

    if (rate < 0.1f)
        return 0.1f;

    if (rate > 50.0f)
        return 50.0f;

    return rate;
}

void ApplyGhostSpeed(Player* player)
{
    if (!player || !sConfigMgr->GetOption<bool>("IncreasedGhostSpeed.Enable", true) || !player->HasGhostAura())
        return;

    float const rate = GetGhostSpeedRate();

    player->SetSpeed(MOVE_RUN, (player->GetSpeed(MOVE_RUN) / playerBaseMoveSpeed[MOVE_RUN]) * rate, true);
    player->SetSpeed(MOVE_SWIM, (player->GetSpeed(MOVE_SWIM) / playerBaseMoveSpeed[MOVE_SWIM]) * rate, true);
}

void ResetPlayerSpeed(Player* player)
{
    if (!player)
        return;

    player->UpdateSpeed(MOVE_RUN, true);
    player->UpdateSpeed(MOVE_SWIM, true);
}
}

class IncreasedGhostSpeedPlayerScript : public PlayerScript
{
public:
    IncreasedGhostSpeedPlayerScript() : PlayerScript("IncreasedGhostSpeedPlayerScript", {
        PLAYERHOOK_ON_LOGIN,
        PLAYERHOOK_ON_PLAYER_RELEASED_GHOST,
        PLAYERHOOK_ON_PLAYER_RESURRECT
    }) { }

    void OnPlayerLogin(Player* player) override
    {
        ApplyGhostSpeed(player);
    }

    void OnPlayerReleasedGhost(Player* player) override
    {
        ApplyGhostSpeed(player);
    }

    void OnPlayerResurrect(Player* player, float /*restore_percent*/, bool& /*applySickness*/) override
    {
        ResetPlayerSpeed(player);
    }
};

void Addmod_increased_ghost_speedScripts()
{
    new IncreasedGhostSpeedPlayerScript();
}
