void Matrix4x4_StoreCurrent(Matrix4x4 *memory) {
    st_ext((float (*)[4])memory);
}

#if defined(SHENMUE_S1_SHC)
void Matrix4x4_LoadCurrent(const Matrix4x4 *memory) {
    ld_ext((float (*)[4])memory);
}
#else
void Matrix4x4_StoreCurrentPairs(Matrix4x4 *memory) {
    st_ext((float (*)[4])memory);
}

void Matrix4x4_LoadCurrentPairs(const Matrix4x4 *memory) {
    ld_ext((float (*)[4])memory);
}
#endif
