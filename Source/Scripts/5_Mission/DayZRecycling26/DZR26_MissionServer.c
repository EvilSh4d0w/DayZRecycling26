modded class MissionServer
{
	override void OnInit()
	{
		super.OnInit();
		DZR26_CompostConfig.Load();
		DZR26_PackagingConfig.Load();
	}

	override void OnClientReadyEvent(PlayerIdentity identity, PlayerBase player)
	{
		super.OnClientReadyEvent(identity, player);
		if (player)
			player.DZR26_SendRecyclingSettings(identity);
	}

	override void OnClientReconnectEvent(PlayerIdentity identity, PlayerBase player)
	{
		super.OnClientReconnectEvent(identity, player);
		if (player)
			player.DZR26_SendRecyclingSettings(identity);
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
		}
		super.OnInit();
	}
}
