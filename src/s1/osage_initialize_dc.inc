    work->character = character;
    work->targetCharacter = nullptr;
    work->targetProfile = nullptr;
    work->profile = nullptr;
    work->deltaOverride = 0.0f;
    work->segments = nullptr;
    if (shenGetNodeByChildIdx(model, 120))
        work->distanceLimit = 144.0f;
#if OSAG_RETAIL_INIT
    else {
        register const float distanceLimit = 36.0f;
        if (shenGetNodeByChildIdx(model, 123) || shenGetNodeByChildIdx(model, 129) || shenGetNodeByChildIdx(model, 130))
            work->distanceLimit = distanceLimit;
        else
            work->distanceLimit = 4.0f;
    }
    if (!(work->imageName = IMGM_GetSelectedModelName(character)))
        return;
    switch (work->imageName) {
    case SHEN_NAME4('J', 'O', 'J', 'L'):
    case SHEN_NAME4('J', 'O', 'J', 'M'):
        break;
    default:
        work->imageName &= 0xffffffU;
        break;
    }
#else
    else if (shenGetNodeByChildIdx(model, 123) || shenGetNodeByChildIdx(model, 129) || shenGetNodeByChildIdx(model, 130))
        work->distanceLimit = 36.0f;
    else
        work->distanceLimit = 4.0f;
    work->imageName = IMGM_GetSelectedModelName(character);
    if (!work->imageName)
        return;
    if (work->imageName != SHEN_NAME_VALUE(kOsageLongModelNames[0]) && work->imageName != SHEN_NAME_VALUE(kOsageLongModelNames[1]))
        work->imageName &= 0xffffffU;
#endif
    work->profile = OSAG_SelectCollisionProfile(work->imageName);
    switch (work->imageName) {
    case SHEN_NAME4('K', 'O', 'K', 0):
        g_osageScaleControls[1] = 0.0f;
        g_osageScaleControls[0] = 0.0f;
        g_osageAngleOffsets[1][2] = 0.0f;
        g_osageAngleOffsets[1][1] = 0.0f;
        g_osageAngleOffsets[1][0] = 0.0f;
        g_osageAngleOffsets[0][2] = 0.0f;
        g_osageAngleOffsets[0][1] = 0.0f;
        g_osageAngleOffsets[0][0] = 0.0f;
        break;
    case SHEN_NAME4('S', 'I', 'H', 0):
    case SHEN_NAME4('S', 'I', 'N', 0):
    case SHEN_NAME4('H', 'G', 'R', 0):
    case SHEN_NAME4('M', 'G', 'R', 0):
    case SHEN_NAME4('S', 'I', 'X', 0):
    case SHEN_NAME4('S', 'I', 'Y', 0):
        g_osageHairOffset = 0.0f;
        break;
    case SHEN_NAME4('N', 'Z', 'M', 0):
    case SHEN_NAME4('H', 'G', 'N', 0):
        g_osageHairDelta = 0.0f;
        break;
    case SHEN_NAME4('H', 'H', 'M', 0):
    case SHEN_NAME4('H', 'H', 'N', 0):
    case SHEN_NAME4('H', 'H', 'T', 0):
    case SHEN_NAME4('H', 'H', 'Y', 0):
        work->distanceLimit = 2500.0f;
        break;
    }
    Matrix4x4_Push(nullptr);
#if defined(SHENMUE_S1_SHC)
    UnitCurrentMatrix();
#else
    njUnitMatrix(nullptr);
#endif
    OSAG_AllocateSegments(work, model);
    MATRIX_CALL(Pop)(1);
