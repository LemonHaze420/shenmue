void OSAG_UpdateNodeTree(Mt5Object *model) {
    for (;;) {
        OsageSegment *segment;

        Matrix4x4_Push(nullptr);
        segment = (OsageSegment *)model->attachment;
        if (segment && segment->tag == COMPONENT_OSAG) {
            if (segment->nodeKind < 0) {
                const Mt5Object *endpoint;

                segment->nodeKind = model->kind;
                OSAG_SetBaseRotation(segment, 1, 0);
                OSAG_UpdateLocalEndpoint(segment, model);
                segment->previousEndpoint = segment->localEndpoint;
                segment->rotation = model->rotation;
                OSAG_ApplyEulerTransform(model, segment);
                Matrix4x4_Push(nullptr);
                endpoint = model->child ? model->child : model;
                Matrix4x4_preTranslate(endpoint->position.x, endpoint->position.y, endpoint->position.z);
                GetTranslation(&segment->worldEndpoint);
                MATRIX_CALL(Pop)(1);
            } else if (!PAUS_GetMenuPauseState()) {
                segment->updateFlags = ((uint8_t)(((segment->updateFlags & 7U) << 1U) | (segment->updateFlags & 0xf0U)));
                g_osageRandomX = SHEN_FMA(5.0f, RandomFloat(), -2.5f);
                g_osageRandomZ = SHEN_FMA(5.0f, RandomFloat(), -2.5f);
                switch (segment->nodeKind) {
                case 120:
                    OSAG_UpdateHair(segment, model);
                    break;
                case 121:
                    OSAG_UpdatePendant(segment, model);
                    break;
                case 122:
                    OSAG_UpdateBodyChain(segment, model);
                    break;
                case 123:
                    OSAG_UpdateAccessory(segment, model);
                    break;
                case 124:
                    OSAG_UpdateNode124(segment, model);
                    break;
                case 125:
                    OSAG_UpdateNode125(segment, model);
                    break;
                case 126:
                    OSAG_UpdateNode126(segment, model);
                    break;
                case 127:
                    OSAG_UpdateNode127(segment, model);
                    break;
                case 128:
                    OSAG_UpdateNode128(segment, model);
                    break;
                case 129:
                    OSAG_UpdateNode129(segment, model);
                    break;
                case 130:
                    OSAG_UpdateNode130(segment, model);
                    break;
                case 141:
                    OSAG_UpdateNode141(segment, model);
                    break;
#if defined(SHENMUE_TARGET_S1_DC_PASSPORT)
                case 131:
                    OSAG_UpdateNode131(segment, model);
                    break;
#endif
                default:
                    OSAG_ResetSegment(segment, model);
                    break;
                }
                if (segment->updateFlags & 0xf0U)
                    segment->updateFlags = ((uint8_t)(((segment->updateFlags + 0x10U) & 0xf0U) | (segment->updateFlags & 0xfU)));
            } else {
                model->transform = &segment->transform;
            }
        }
        if (model->transform) {
            LoadMatrix(model->transform);
        } else {
            Matrix4x4_preTranslate(model->position.x, model->position.y, model->position.z);
            if (model->rotation.z)
                Matrix4x4_RotateAroundZ_Wrapper(model->rotation.z);
            if (model->rotation.y)
                Matrix4x4_RotateAroundY_Wrapper(model->rotation.y);
            if (model->rotation.x)
                Matrix4x4_RotateAroundX_Wrapper(model->rotation.x);
        }
        if (model->child)
            OSAG_UpdateNodeTree(model->child);
        MATRIX_CALL(Pop)(1);
        if (!model->sibling)
            return;
        model = model->sibling;
    }
}
