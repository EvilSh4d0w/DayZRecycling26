#ifndef PLATFORM_CONSOLE
// Keep the vanilla cargo grid and its drag/drop handlers, but give each storage
// its own header and UI-only open state.
class DZR_CR_WorkbenchStorageView : ContainerWithCargo
{
	override void SetOpenState(bool state)
	{
		m_Closed = !state;
		OnShow();
	}

	override bool IsDisplayable()
	{
		return !m_Closed && super.IsDisplayable();
	}

	override void Open()
	{
		if (m_LockCargo)
			return;

		m_Closed = false;
		DZR_CR_UpdateContent();
		DZR_CR_RefreshNavigation();
	}

	override void Close()
	{
		if (m_LockCargo)
			return;

		m_Closed = true;
		DZR_CR_UpdateContent();
		DZR_CR_RefreshNavigation();
	}

	override void CloseButtonOnMouseButtonDown()
	{
		Toggle();
	}

	override void OnShow()
	{
		m_RootWidget.Show(true);
		if (m_ParentWidget)
			m_ParentWidget.Show(true);
		DZR_CR_UpdateContent();
	}

	protected void DZR_CR_UpdateContent()
	{
		if (m_CargoGrid)
		{
			if (!m_Closed && !m_LockCargo)
				m_CargoGrid.OnShow();
			else
				m_CargoGrid.OnHide();
		}

		if (m_ClosableHeader)
		{
			ImageWidget button = ImageWidget.Cast(m_ClosableHeader.GetMainWidget().FindAnyWidget("collapse_button"));
			if (button)
			{
				if (m_Closed)
					button.LoadImageFile(0, "set:dayz_gui image:icon_plus");
				else
					button.LoadImageFile(0, "set:dayz_gui image:icon_minus");
			}
		}

		if (m_RootWidget)
			m_RootWidget.Update();
	}

	protected void DZR_CR_RefreshNavigation()
	{
		Container parent = Container.Cast(m_Parent);
		if (parent)
			parent.RecomputeOpenedContainers();
		if (m_Parent && m_Parent.m_Parent)
			m_Parent.m_Parent.Refresh();
		Inventory.GetInstance().UpdateConsoleToolbar();
	}
}

modded class ContainerWithCargoAndAttachments
{
	protected ref map<EntityAI, ref DZR_CR_WorkbenchStorageView> m_DZR_CR_StorageViews;

	protected bool DZR_CR_IsStorageSlot(string slot)
	{
		return slot == "DZR_CR_AmmoBox" || slot == "DZR_CR_WeaponCrate" || slot == "DZR_CR_BlueBarrel" || slot == "DZR_CR_YellowBarrel" || slot == "DZR_CR_FirewoodStorage";
	}

	override void AttachmentAddedEx(EntityAI item, string slot, EntityAI parent, bool immedUpdate = true)
	{
		super.AttachmentAddedEx(item, slot, parent, immedUpdate);

		if (!m_Entity || !m_Entity.IsInherited(DZR_CR_Workbench) || parent != m_Entity || !DZR_CR_IsStorageSlot(slot))
			return;

		// Nested attachment slots need their own combined view; leave those vanilla.
		if (m_AttachmentAttachmentsContainers.Contains(item))
			return;

		CargoContainer oldCargo = m_AttachmentCargos.Get(item);
		if (!oldCargo)
			return;

		if (!m_DZR_CR_StorageViews)
			m_DZR_CR_StorageViews = new map<EntityAI, ref DZR_CR_WorkbenchStorageView>;
		if (m_DZR_CR_StorageViews.Contains(item))
			return;

		int sort = oldCargo.GetRootWidget().GetSort();
		Remove(oldCargo);
		m_AttachmentCargos.Remove(item);
		delete oldCargo;

		DZR_CR_WorkbenchStorageView view = new DZR_CR_WorkbenchStorageView(this, -1);
		view.GetRootWidget().SetSort(sort);
		view.SetEntity(item, 0, false);
		// The vanilla attachment header was not a draggable item header.
		view.GetHeader().GetMainWidget().ClearFlags(WidgetFlags.DRAGGABLE);
		m_DZR_CR_StorageViews.Insert(item, view);

		RecomputeContainers();
		RecomputeOpenedContainers();
		if (m_Parent && immedUpdate)
			m_Parent.Refresh();
	}

	override void AttachmentRemoved(EntityAI item, string slot, EntityAI parent)
	{
		if (m_DZR_CR_StorageViews)
		{
			DZR_CR_WorkbenchStorageView view = m_DZR_CR_StorageViews.Get(item);
			if (view)
			{
				Remove(view);
				m_DZR_CR_StorageViews.Remove(item);
				delete view;
			}
		}

		super.AttachmentRemoved(item, slot, parent);
	}

	override void RecomputeContainers()
	{
		super.RecomputeContainers();
		if (!m_DZR_CR_StorageViews)
			return;

		foreach (EntityAI item, DZR_CR_WorkbenchStorageView view : m_DZR_CR_StorageViews)
		{
			int sort = view.GetRootWidget().GetSort();
			int index = 0;
			while (index < m_Body.Count() && m_Body[index].GetRootWidget().GetSort() <= sort)
				index++;
			if (index < m_Body.Count())
				m_Body.InsertAt(view, index);
			else
				m_Body.Insert(view);
		}
	}

	override void UnfocusAll()
	{
		super.UnfocusAll();
		if (m_DZR_CR_StorageViews)
		{
			foreach (EntityAI item, DZR_CR_WorkbenchStorageView view : m_DZR_CR_StorageViews)
				view.UnfocusAll();
		}
	}
}
#endif
