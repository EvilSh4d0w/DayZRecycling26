class DZR_CR_FirewoodStorage : Container_Base
{
	override bool CanReceiveItemIntoCargo(EntityAI item)
	{
		return super.CanReceiveItemIntoCargo(item) && item && item.IsKindOf("Firewood");
	}
}

modded class BarrelHoles_Red
{
	override bool CanBeIgnitedBy(EntityAI igniter = null)
	{
		EntityAI parent = GetHierarchyParent();
		if (parent && parent.IsInherited(DZR_CR_Workbench))
			return HasAnyKindling() && !IsBurning() && IsOpen();

		return super.CanBeIgnitedBy(igniter);
	}

	override bool CanDetachAttachment(EntityAI parent)
	{
		if (parent && parent.IsInherited(DZR_CR_Workbench) && IsBurning())
			return false;

		return super.CanDetachAttachment(parent);
	}
}
