//
//  ACM
//  ACM Equip Cloth Node Fallback
//
//  Original ACM-owned script for the modular framework.
//==================================================================================================

/*!
	Vanilla "Equip" only looks for a loadout slot on the character itself. Items whose
	loadout area only exists on worn gear (sleeve patches on a top, for example) have
	no such slot, so Equip silently did nothing and the item stayed on the ground.

	When the character has no slot for the item, this routes it into the worn
	cloth-node storage (ClothNodeStorageComponent / ACM_ClothNodeStorageComponent)
	that hosts the item's area instead. Everything the character can equip directly
	still goes through the vanilla path unchanged.
*/
modded class SCR_EquipClothAction
{
	override void PerformAction(IEntity pOwnerEntity, IEntity pUserEntity)
	{
		if (ACM_TryEquipIntoWornClothNode(pOwnerEntity, pUserEntity))
			return;

		super.PerformAction(pOwnerEntity, pUserEntity);
	}

	protected bool ACM_TryEquipIntoWornClothNode(IEntity item, IEntity user)
	{
		if (!item || !user)
			return false;

		SCR_InventoryStorageManagerComponent manager = SCR_InventoryStorageManagerComponent.Cast(user.FindComponent(SCR_InventoryStorageManagerComponent));
		if (!manager)
			return false;

		// The character has its own slot for this item: leave it to vanilla.
		if (manager.CanInsertItem(item, EStoragePurpose.PURPOSE_LOADOUT_PROXY))
			return false;

		array<BaseInventoryStorageComponent> storages = {};
		manager.GetStorages(storages);

		foreach (BaseInventoryStorageComponent storage : storages)
		{
			ClothNodeStorageComponent clothNode = ClothNodeStorageComponent.Cast(storage);
			if (!clothNode || clothNode.GetOwner() == item)
				continue;

			if (!clothNode.CanStoreItem(item, -1))
				continue;

			if (!manager.CanInsertItemInStorage(item, clothNode, -1))
				continue;

			return manager.TryInsertItemInStorage(item, clothNode, -1);
		}

		return false;
	}
}
