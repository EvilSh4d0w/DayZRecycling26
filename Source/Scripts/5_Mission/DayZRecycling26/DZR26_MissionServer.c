modded class MissionServer
{
	override void OnInit()
	{
		super.OnInit();
		DZR26_CompostConfig.Load();
		DZR26_PackagingConfig.Load();
		DZR26_IgCDiscordConfig.Load();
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
		}
		else
		{
			DZR26_IgCDiscordConfig.ApplyLocalServerSettings();
		}
		super.OnInit();
	}
}
