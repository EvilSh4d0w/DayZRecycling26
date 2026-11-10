modded class MissionServer
{
	override void OnInit()
	{
		super.OnInit();
		DZR26_CompostConfig.Load();
	}

	override void OnClientReadyEvent(PlayerIdentity identity, PlayerBase player)
	{
		super.OnClientReadyEvent(identity, player);
		if (player)
			player.DZR26_SendCompostSettings(identity);
	}

	override void OnClientReconnectEvent(PlayerIdentity identity, PlayerBase player)
	{
		super.OnClientReconnectEvent(identity, player);
		if (player)
			player.DZR26_SendCompostSettings(identity);
	}
}

modded class MissionGameplay
{
	override void OnInit()
	{
		if (!GetGame().IsServer())
			DZR26_CompostConfig.ResetClient();
		super.OnInit();
	}
}
