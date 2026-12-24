#include "platform/dc/audio.hpp"

namespace {
const shenmue::dc::sdk::AudioLibraryInterface *audioInterface;
void *audioObject;
} // namespace

extern "C" void mwRnaSetupSnd(const shenmue::dc::sdk::AudioLibraryInterface *interface, void *object) {
    if (!interface || !interface->initialize || !interface->open)
        __builtin_trap();
    if (audioInterface && audioInterface->finish)
        audioInterface->finish();
    audioInterface = interface;
    audioObject = object;
    audioInterface->initialize(audioObject);
}

#if defined(_WIN32)
namespace shenmue {
namespace s2 {
std::int32_t ExecuteAicaCommand(std::uint32_t command, std::uint32_t bank, std::int32_t value) {
    return nlsndExecuteAicaCommand(bank, command, value);
}
} // namespace s2
} // namespace shenmue
#endif
