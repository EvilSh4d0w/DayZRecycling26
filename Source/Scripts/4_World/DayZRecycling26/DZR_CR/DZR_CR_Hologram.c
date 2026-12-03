modded class Hologram
{
	protected bool DZR_CR_IsWorkbenchProjection()
	{
		return m_Projection && m_Projection.IsInherited(DZR_CR_WorkbenchKitPlacing);
	}

	protected vector DZR_CR_GetCollisionCenter(vector minMax[2])
	{
		return m_Projection.ModelToWorld((minMax[0] + minMax[1]) * 0.5) + "0 0.05 0";
	}

	protected array<Object> DZR_CR_GetCollisionExclusions(ItemBase actionItem)
	{
		array<Object> exclusions = {m_Projection, m_Player};
		if (actionItem)
			exclusions.Insert(actionItem);
		return exclusions;
	}

	override bool IsCollidingBBox(ItemBase action_item = null)
	{
		if (!DZR_CR_IsWorkbenchProjection())
			return super.IsCollidingBBox(action_item);
		if (CfgGameplayHandler.GetDisableIsCollidingBBoxCheck())
			return false;

		vector minMax[2];
		GetProjectionCollisionBox(minMax);
		return GetGame().IsBoxCollidingGeometry(DZR_CR_GetCollisionCenter(minMax), GetProjectionOrientation(), GetCollisionBoxSize(minMax), ObjIntersectFire, ObjIntersectGeom, DZR_CR_GetCollisionExclusions(action_item));
	}

	override bool IsCollidingGeometryProxy(ItemBase action_item = null)
	{
		if (!DZR_CR_IsWorkbenchProjection())
			return super.IsCollidingGeometryProxy(action_item);
		if (CfgGameplayHandler.GetDisableIsCollidingBBoxCheck())
			return false;

		vector minMax[2];
		GetProjectionCollisionBox(minMax);
		BoxCollidingParams params = new BoxCollidingParams();
		params.SetParams(DZR_CR_GetCollisionCenter(minMax), GetProjectionOrientation(), GetCollisionBoxSize(minMax), ObjIntersect.View, ObjIntersect.Geom, false);
		return GetGame().IsBoxCollidingGeometryProxy(params, DZR_CR_GetCollisionExclusions(action_item));
	}
}
