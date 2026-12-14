class DZR_CR_RecipeSync
{
	static const int CHUNK_SIZE = 512;
	static const int MAX_DATA_SIZE = 1048576;
	protected static int s_TransferId;
	protected static int s_ClientTransferId;
	protected static int s_ClientLength;
	protected static int s_ClientOffset;
	protected static string s_ClientData;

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

		if (data.Length() < 1 || data.Length() > MAX_DATA_SIZE)
		{
			Print("[DZR_CR] ERROR: Recipe synchronization exceeds the supported data size: " + data.Length().ToString());
			SendStatus(player, identity, DZR_CR_RecipeConfig.STATUS_REJECTED, "#STR_DZR_CR_STATUS_LOAD_FAILED", 0);
			return;
		}

		s_TransferId++;
		if (s_TransferId < 1)
			s_TransferId = 1;
		for (int offset = 0; offset < data.Length(); offset += CHUNK_SIZE)
		{
			int length = data.Length() - offset;
			if (length > CHUNK_SIZE)
				length = CHUNK_SIZE;
			ScriptRPC rpc = new ScriptRPC;
			string chunk = data.Substring(offset, length);
			if (!rpc.Write(s_TransferId) || !rpc.Write(data.Length()) || !rpc.Write(offset) || !rpc.Write(chunk))
			{
				Print("[DZR_CR] ERROR: Could not serialize recipe synchronization packet at offset " + offset.ToString());
				SendStatus(player, identity, DZR_CR_RecipeConfig.STATUS_REJECTED, "#STR_DZR_CR_STATUS_LOAD_FAILED", 0);
				return;
			}
			rpc.Send(player, DZR_CR_RecipeConfig.SYNC_RPC, true, identity);
		}
		Print("[DZR_CR] Sent " + DZR_CR_RecipeConfig.Count().ToString() + " recipes in bounded packets (" + data.Length().ToString() + " characters).");
	}

	static void ResetTransfer()
	{
		GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).Remove(OnTransferTimeout);
		s_ClientTransferId = 0;
		s_ClientLength = 0;
		s_ClientOffset = 0;
		s_ClientData = "";
	}

	static void OnTransferTimeout()
	{
		ReportReceiveError("Recipe synchronization timed out before all packets arrived.");
	}

	static bool ReceiveChunk(int transferId, int totalLength, int offset, string chunk, out string errorMessage)
	{
		errorMessage = "";
		if (transferId < 1 || totalLength < 1 || totalLength > MAX_DATA_SIZE || offset < 0 || offset >= totalLength || chunk.Length() < 1 || chunk.Length() > CHUNK_SIZE || chunk.Length() > totalLength - offset)
		{
			errorMessage = "Invalid recipe synchronization packet.";
			ResetTransfer();
			return false;
		}
		if (offset == 0)
		{
			ResetTransfer();
			s_ClientTransferId = transferId;
			s_ClientLength = totalLength;
		}
		if (transferId != s_ClientTransferId || totalLength != s_ClientLength || offset != s_ClientOffset)
		{
			errorMessage = "Incomplete or out-of-order recipe synchronization.";
			ResetTransfer();
			return false;
		}
		s_ClientData += chunk;
		s_ClientOffset += chunk.Length();
		GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).Remove(OnTransferTimeout);
		GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(OnTransferTimeout, 15000, false);
		if (s_ClientOffset == s_ClientLength)
		{
			string data = s_ClientData;
			ResetTransfer();
			if (!DZR_CR_RecipeConfig.ApplyServerData(data, errorMessage))
				return false;
			Print("[DZR_CR] Received " + DZR_CR_RecipeConfig.Count().ToString() + " synchronized recipes.");
			DZR_CR_WorkbenchMenu.RefreshActive();
		}
		return true;
	}

	static void ReportReceiveError(string errorMessage)
	{
		ResetTransfer();
		DZR_CR_RecipeConfig.ResetClient();
		Print("[DZR_CR] ERROR: Could not apply the synchronized recipe list: " + errorMessage);
		DZR_CR_WorkbenchMenu.RefreshActive();
		DZR_CR_WorkbenchMenu.ReceiveStatus(DZR_CR_RecipeConfig.STATUS_REJECTED, "#STR_DZR_CR_STATUS_LOAD_FAILED", 0);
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
		if (rpc_type == DZR_CR_RecipeConfig.SYNC_RPC && GetGame().IsClient() && !GetGame().IsServer())
		{
			int transferId;
			int totalLength;
			int offset;
			string chunk;
			string errorMessage;
			if (!ctx.Read(transferId) || !ctx.Read(totalLength) || !ctx.Read(offset) || !ctx.Read(chunk))
			{
				DZR_CR_RecipeSync.ReportReceiveError("Could not read the recipe synchronization packet.");
				return;
			}
			if (!DZR_CR_RecipeSync.ReceiveChunk(transferId, totalLength, offset, chunk, errorMessage))
				DZR_CR_RecipeSync.ReportReceiveError(errorMessage);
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

		if (rpc_type != DZR_CR_RecipeConfig.START_RPC)
		{
			if (rpc_type != DZR_CR_RecipeConfig.SYNC_RPC && rpc_type != DZR_CR_RecipeConfig.STATUS_RPC)
				super.OnRPC(sender, rpc_type, ctx);
			return;
		}
		if (!GetGame().IsServer())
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
