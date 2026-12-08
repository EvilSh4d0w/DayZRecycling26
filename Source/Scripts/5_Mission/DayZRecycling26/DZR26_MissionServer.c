modded class MissionServer
{
	override void OnInit()
	{
		super.OnInit();
		DZR26_CompostConfig.Load();
		DZR26_PackagingConfig.Load();
		DZR26_IgCDiscordConfig.Load();
		DZR_CR_RecipeConfig.Initialize();
		if (DZR_CR_RecipeReloadConfig.Initialize() && DZR_CR_RecipeReloadConfig.IsEnabled())
			DZR_CR_ScheduleRecipeReload();
	}

	void ~MissionServer()
	{
		if (GetGame())
			GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).Remove(DZR_CR_ReloadRecipes);
	}

	protected void DZR_CR_ScheduleRecipeReload()
	{
		GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(DZR_CR_ReloadRecipes, DZR_CR_RecipeReloadConfig.GetIntervalSeconds() * 1000, false);
	}

	protected void DZR_CR_ReloadRecipes()
	{
		DZR_CR_RecipeReloadConfig.Refresh();
		if (!DZR_CR_RecipeReloadConfig.IsEnabled())
			return;
		DZR_CR_RecipeConfig.Load();
		DZR_CR_ScheduleRecipeReload();
	}

	override void OnClientReadyEvent(PlayerIdentity identity, PlayerBase player)
	{
		super.OnClientReadyEvent(identity, player);
		if (player)
			player.DZR26_SendRecyclingSettings(identity);
	}

	override void InvokeOnConnect(PlayerBase player, PlayerIdentity identity)
	{
		super.InvokeOnConnect(player, identity);
		if (player)
			player.DZR26_SendIgCDiscordSettings(identity);
	}

	override void OnClientReconnectEvent(PlayerIdentity identity, PlayerBase player)
	{
		super.OnClientReconnectEvent(identity, player);
		if (player)
		{
			player.DZR26_SendRecyclingSettings(identity);
			player.DZR26_SendIgCDiscordSettings(identity);
		}
	}
}

modded class MissionGameplay
{
	override void OnInit()
	{
		if (!GetGame().IsServer())
		{
			DZR26_CompostConfig.ResetClient();
			DZR26_PackagingConfig.ResetClient();
			DZR26_IgCDiscordConfig.ResetClient();
			DZR_CR_RecipeConfig.ResetClient();
		}
		else
		{
			DZR26_IgCDiscordConfig.ApplyLocalServerSettings();
		}
		super.OnInit();
	}
}
