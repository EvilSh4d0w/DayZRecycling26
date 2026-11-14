modded class ChatInputMenu
{
	override bool OnChange(Widget w, int x, int y, bool finished)
	{
		// DE: Nur fertige Eingaben mit Praefix werden zusaetzlich weitergeleitet.
		// EN: Only completed inputs with the prefix are forwarded.
		if (finished && m_edit_box && DZR26_P2PDiscordConfig.IsClientEnabled())
		{
			string fullMessage = m_edit_box.GetText();
			string prefix = DZR26_P2PDiscordConfig.GetClientPrefix();
			if (fullMessage.Length() > prefix.Length() && fullMessage.Substring(0, prefix.Length()) == prefix)
				DZR26_P2PDiscordClient.Send(fullMessage);
		}

		// DE: super behaelt die normale Anzeige der Nachricht im DayZ-Chat bei.
		// EN: Calling super preserves normal visibility in DayZ chat.
		return super.OnChange(w, x, y, finished);
	}
}

class DZR26_P2PDiscordClient
{
	static void Send(string fullMessage)
	{
		PlayerBase player = PlayerBase.Cast(GetGame().GetPlayer());
		if (!player)
			return;

		if (GetGame().IsServer())
		{
			// DE: Bei einem lokalen Host wird direkt verarbeitet, ohne RPC an sich selbst.
			// EN: A listen-server host handles the message directly instead of RPCing itself.
			DZR26_P2PDiscordServer.HandleMessage(player, player.GetIdentity(), fullMessage);
			return;
		}

		ScriptRPC rpc = new ScriptRPC();
		rpc.Write(fullMessage);
		rpc.Send(player, DZR26_P2PDiscordConfig.MESSAGE_RPC, true, null);
	}
}
