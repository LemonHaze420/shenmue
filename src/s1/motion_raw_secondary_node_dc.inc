#if SHENMUE_IS_DEMO
#define MOTN_RAW_KIND(n) ((int8_t)(n)->kind)
#else
#define MOTN_RAW_KIND(n) ((int8_t)(n)->nodeKind)
#endif

void MOTN_EvaluateRawSecondaryNode(MotionNodeRuntime *node, MotionRawFrameContext *context, const int16_t *current, const int16_t *next) {
    int32_t channel;
    int32_t child;
    int32_t euler[3];
    Vector3 position;
    if ((int8_t)node->nodeId == (uint16_t)g_pMotion->secondaryNodeId) {
        GetMatrix(&g_motnSecondaryAnchorFrame);
        g_pMotion->sourceNodes = node;
    }
    node->effectorPosition.x = node->bindPosition->x;
    node->effectorPosition.y = node->bindPosition->y;
    node->effectorPosition.z = node->bindPosition->z;
    node->bindEuler.x = (int16_t)node->bindEulerSource->x;
    node->bindEuler.y = (int16_t)node->bindEulerSource->y;
    node->bindEuler.z = (int16_t)node->bindEulerSource->z;
    if ((int8_t)node->MNR_U_U bindFlags & 1)
        Matrix4x4_Push(nullptr);
    Matrix4x4_preTranslate(node->bindPosition->x, node->bindPosition->y, node->bindPosition->z);
    if (node->flags) {
        GetTranslation(&position);
        UnitCurrentMatrix();
        Matrix4x4_preTranslate(position.x, position.y, position.z);
    }
    channel = g_motnMirror ? (int8_t)node->MNR_U_U pairedKeyframeSlot : (int8_t)node->keyframeSlot;
    if (channel) {
        switch ((int8_t)node->nodeId) {
        case 10:
        case 16:
        case 25:
        case 32:
        case 41:
            euler[0] = 0;
            euler[1] = 0;
            euler[2] = current[channel] + (int16_t)(int32_t)((next[channel] - current[channel]) * context->fraction);
            break;
#if SHENMUE_IS_DEMO
        case 27:
        case 34:
            euler[2] = (int32_t)(current[channel + 2] + (int16_t)(next[channel + 2] - current[channel + 2]) * context->fraction);
            euler[1] = (int16_t)(current[channel + 1] + (int16_t)(int32_t)((next[channel + 1] - current[channel + 1]) * context->fraction));
            euler[0] = (int32_t)(current[channel] + (int16_t)(next[channel] - current[channel]) * context->fraction);
            break;
#endif
        default:
            euler[2] = (int32_t)(current[channel + 2] + (int16_t)(next[channel + 2] - current[channel + 2]) * context->fraction);
            euler[1] = (int32_t)(current[channel + 1] + (int16_t)(next[channel + 1] - current[channel + 1]) * context->fraction);
            euler[0] = (int32_t)(current[channel] + (int16_t)(next[channel] - current[channel]) * context->fraction);
            break;
        }
        if (g_motnMirror && MOTN_RAW_KIND(node) != 4) {
            if (node->nodeId == 4) {
                euler[0] = (int32_t)(-32768.0f - euler[0] * 1.0f);
                euler[1] = (int32_t)(-0.0f - euler[1] * 1.0f);
                euler[2] = (int32_t)(euler[2] * 1.0f + -0.0f);
            } else {
                euler[0] = (int32_t)(euler[0] * kMotionMirrorDirections[MOTN_RAW_KIND(node)][0] - kMotionMirrorDirections[MOTN_RAW_KIND(node)][3] * 65536.0f);
                euler[1] = (int32_t)(euler[1] * kMotionMirrorDirections[MOTN_RAW_KIND(node)][1] - kMotionMirrorDirections[MOTN_RAW_KIND(node)][4] * 65536.0f);
                euler[2] = (int32_t)(euler[2] * kMotionMirrorDirections[MOTN_RAW_KIND(node)][2] - kMotionMirrorDirections[MOTN_RAW_KIND(node)][5] * 65536.0f);
            }
        }
        node->bindEuler.x = (int16_t)euler[0];
        node->bindEuler.y = (int16_t)euler[1];
        node->bindEuler.z = (int16_t)euler[2];
        Matrix4x4_SetViewMatrixFromEuler(euler[0], euler[1], euler[2]);
    } else if (node->nodeId == 20 || node->nodeId == 37 || node->nodeId == 22 || node->nodeId == 29) {
        Matrix4x4_SetViewMatrixFromEuler(node->bindEulerSource->x, node->bindEulerSource->y, node->bindEulerSource->z);
    }
    Matrix4x4_StoreCurrentPairs(node->transform);
    node->MNR_U_U bindFlags |= 2U;
    for (child = 0; child < (int8_t)node->childCount; ++child)
        MOTN_EvaluateRawSecondaryNode(node->children[child], context, current, next);
    if ((int8_t)node->MNR_U_U bindFlags & 1)
        Matrix4x4_Pop(1);
}

#undef MOTN_RAW_KIND
