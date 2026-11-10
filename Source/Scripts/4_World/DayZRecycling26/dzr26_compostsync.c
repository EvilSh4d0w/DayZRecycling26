modded class PlayerBase
{
	void DZR26_SendCompostSettings(PlayerIdentity identity)
	{
		if (!GetGame().IsServer() || !identity)
			return;

		string data;
		string errorMessage;
		if (!DZR26_CompostConfig.SerializeForClient(data, errorMessage))
		{
			Print("[DayZRecycling26] ERROR: Could not synchronize compost configuration: " + errorMessage);
			return;
		}

		ScriptRPC rpc = new ScriptRPC();
		rpc.Write(data);
		rpc.Send(this, DZR26_CompostConfig.SYNC_RPC, true, identity);
	}

	override void OnRPC(PlayerIdentity sender, int rpc_type, ParamsReadContext ctx)
	{
		super.OnRPC(sender, rpc_type, ctx);

		if (rpc_type != DZR26_CompostConfig.SYNC_RPC || !GetGame().IsClient() || GetGame().IsServer())
			return;

		string data;
		string errorMessage;
		if (!ctx.Read(data))
		{
			DZR26_CompostConfig.ResetClient();
			Print("[DayZRecycling26] ERROR: Could not read the server compost configuration.");
			return;
		}

		if (!DZR26_CompostConfig.ApplyServerSettings(data, errorMessage))
			Print("[DayZRecycling26] ERROR: Could not apply the server compost configuration: " + errorMessage);
		else
			Print("[DayZRecycling26] Server compost configuration synchronized.");
	}
}
