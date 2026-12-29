void TELM_SetTargetTaskAndMode(TelephoneWork *work, uint32_t ownerId, uint32_t targetId, int32_t mode) {
    Character *const owner = SCEN_FindCharacterByFunctionId(work->scriptContext, ownerId);
    Character *const target = SCEN_FindCharacterByFunctionId(work->scriptContext, targetId);
    TelephoneWork *const phone = ((TelephoneWork *)(GetHeapMemoryForMODL(owner, SHEN_NAME_VALUE(COMPONENT_TELM))));
    phone->currentPeerNode = target;
    phone->currentPeerMode = mode;
}

void TELM_ClearTargetTask(TelephoneWork *work, uint32_t ownerId) {
    Character *const owner = SCEN_FindCharacterByFunctionId(work->scriptContext, ownerId);
    TelephoneWork *const phone = ((TelephoneWork *)(GetHeapMemoryForMODL(owner, SHEN_NAME_VALUE(COMPONENT_TELM))));
    phone->currentPeerNode = nullptr;
    phone->currentPeerMode = -1;
}
