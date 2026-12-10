class DZR_CR_RecipeSync
{
	static void SendRecipes(PlayerBase player, PlayerIdentity identity)
	{
		if (!GetGame().IsServer() || !player || !identity)
			return;

		string data;
		string errorMessage;
		if (!DZR_CR_RecipeConfig.SerializeForClient(data, errorMessage))
		{
			Print("[DZR_CR] ERROR: Could not synchronize recipes: " + errorMessage);
			SendStatus(player, identity, DZR_CR_RecipeConfig.STATUS_REJECTED, "#STR_DZR_CR_STATUS_LOAD_FAILED", 0);
			return;
		}

		ScriptRPC rpc = new ScriptRPC;
		rpc.Write(data);
		rpc.Send(player, DZR_CR_RecipeConfig.SYNC_RPC, true, identity);
	}

	static void SendStatus(PlayerBase player, PlayerIdentity identity, int status, string message, int durationSeconds)
	{
		if (!GetGame().IsServer() || !player || !identity)
			return;

		ScriptRPC rpc = new ScriptRPC;
		rpc.Write(status);
		rpc.Write(message);
		rpc.Write(durationSeconds);
		rpc.Send(player, DZR_CR_RecipeConfig.STATUS_RPC, true, identity);
	}
}

modded class PlayerBase
{
	override void OnRPC(PlayerIdentity sender, int rpc_type, ParamsReadContext ctx)
	{
		super.OnRPC(sender, rpc_type, ctx);

		if (rpc_type == DZR_CR_RecipeConfig.SYNC_RPC && GetGame().IsClient() && !GetGame().IsServer())
		{
			string data;
			string errorMessage;
			if (!ctx.Read(data) || !DZR_CR_RecipeConfig.ApplyServerData(data, errorMessage))
			{
				DZR_CR_RecipeConfig.ResetClient();
				Print("[DZR_CR] ERROR: Could not apply the synchronized recipe list: " + errorMessage);
				return;
			}
			DZR_CR_WorkbenchMenu.RefreshActive();
			return;
		}

		if (rpc_type == DZR_CR_RecipeConfig.STATUS_RPC && GetGame().IsClient() && !GetGame().IsServer())
		{
			int status;
			string message;
			int durationSeconds;
			if (!ctx.Read(status) || !ctx.Read(message) || !ctx.Read(durationSeconds))
			{
				Print("[DZR_CR] ERROR: Could not read a recipe status update.");
				return;
			}
			DZR_CR_WorkbenchMenu.ReceiveStatus(status, message, durationSeconds);
			return;
		}

		if (rpc_type != DZR_CR_RecipeConfig.START_RPC || !GetGame().IsServer())
			return;

		EntityAI target;
		string recipeId;
		if (!sender || sender != GetIdentity() || !ctx.Read(target) || !ctx.Read(recipeId))
		{
			DZR_CR_RecipeSync.SendStatus(this, sender, DZR_CR_RecipeConfig.STATUS_REJECTED, "#STR_DZR_CR_STATUS_INVALID_REQUEST", 0);
			return;
		}

		DZR_CR_Workbench workbench = DZR_CR_Workbench.Cast(target);
		if (!workbench)
		{
			DZR_CR_RecipeSync.SendStatus(this, sender, DZR_CR_RecipeConfig.STATUS_REJECTED, "#STR_DZR_CR_STATUS_WORKBENCH_UNAVAILABLE", 0);
			return;
		}

		workbench.DZR_CR_StartRecipe(this, sender, recipeId);
	}
}
