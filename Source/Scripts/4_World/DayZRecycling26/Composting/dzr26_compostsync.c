// Client synchronization for the independent module configurations.
modded class PlayerBase
{
	void DZR26_SendRecyclingSettings(PlayerIdentity identity)
	{
		if (!GetGame().IsServer() || !identity)
			return;

		string data;
		string errorMessage;
		if (!DZR26_CompostConfig.SerializeForClient(data, errorMessage))
		{
			Print("[DayZRecycling26] ERROR: Could not synchronize compost configuration: " + errorMessage);
		}
		else
		{
			ScriptRPC compostRPC = new ScriptRPC();
			compostRPC.Write(data);
			compostRPC.Send(this, DZR26_CompostConfig.SYNC_RPC, true, identity);
		}

		if (!DZR26_PackagingConfig.SerializeForClient(data, errorMessage))
		{
			Print("[DayZRecycling26] ERROR: Could not synchronize packaging recycling configuration: " + errorMessage);
		}
		else
		{
			ScriptRPC packagingRPC = new ScriptRPC();
			packagingRPC.Write(data);
			packagingRPC.Send(this, DZR26_PackagingConfig.SYNC_RPC, true, identity);
		}
	}

	override void OnRPC(PlayerIdentity sender, int rpc_type, ParamsReadContext ctx)
	{
		super.OnRPC(sender, rpc_type, ctx);

		if (!GetGame().IsClient() || GetGame().IsServer())
			return;
		if (rpc_type != DZR26_CompostConfig.SYNC_RPC && rpc_type != DZR26_PackagingConfig.SYNC_RPC)
			return;

		string data;
		string errorMessage;
		if (!ctx.Read(data))
		{
			if (rpc_type == DZR26_CompostConfig.SYNC_RPC)
			{
				DZR26_CompostConfig.ResetClient();
				Print("[DayZRecycling26] ERROR: Could not read the server compost configuration.");
			}
			else if (rpc_type == DZR26_PackagingConfig.SYNC_RPC)
			{
				DZR26_PackagingConfig.ResetClient();
				Print("[DayZRecycling26] ERROR: Could not read the server packaging recycling configuration.");
			}
			return;
		}

		if (rpc_type == DZR26_CompostConfig.SYNC_RPC)
		{
			if (!DZR26_CompostConfig.ApplyServerSettings(data, errorMessage))
				Print("[DayZRecycling26] ERROR: Could not apply the server compost configuration: " + errorMessage);
			else
				Print("[DayZRecycling26] Server compost configuration synchronized.");
		}
		else if (rpc_type == DZR26_PackagingConfig.SYNC_RPC)
		{
			if (!DZR26_PackagingConfig.ApplyServerSettings(data, errorMessage))
				Print("[DayZRecycling26] ERROR: Could not apply the server packaging recycling configuration: " + errorMessage);
			else
				Print("[DayZRecycling26] Server packaging recycling configuration synchronized.");
		}
	}
}
