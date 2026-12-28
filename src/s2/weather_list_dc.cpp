#include "s2/weather_particles_dc.hpp"

#if SHENMUE_IS_DC && SHENMUE_IS_S2

#include "s2/hlib.hpp"

namespace shenmue {
namespace s2 {

// @verified - d
WeatherFixcNode *AllocateWeatherFixcNode(std::int32_t index, void *payload) {
    WeatherFixcNode *const node = static_cast<WeatherFixcNode *>(HLib::AllocateTaskData(sizeof(WeatherFixcNode), WEATHER_FIXC_NODE_STORAGE));
    node->previous = 0;
    node->next = 0;
    node->index = index;
    node->payload.pointer = payload;
    return node;
}

// @verified - d
void FreeWeatherFixcNode(WeatherFixcNode *node) {
    DetachWeatherFixcNode(node);
    HLib::FreeTaskData(node);
}

std::int32_t GetWeatherFixcNodeIndex(const WeatherFixcNode *node) {
    return node->index;
}

// @verified - d
void *GetWeatherFixcNodeData(const WeatherFixcNode *node) {
    return node->payload.pointer;
}

// @verified - d
WeatherFixcNode *FindWeatherFixcNode(WeatherFixcNode *node, const void *payload) {
    while (node && node->payload.pointer != payload)
        node = node->next;
    return node;
}

WeatherFixcNode *FindPreviousWeatherFixcNode(WeatherFixcNode *node, const void *payload) {
    while (node && node->payload.pointer != payload)
        node = node->previous;
    return node;
}

WeatherFixcNode *FindWeatherFixcNodeByIndex(WeatherFixcNode *node, std::int32_t index) {
    while (node && node->index != index)
        node = node->next;
    return node;
}

WeatherFixcNode *FindPreviousWeatherFixcNodeByIndex(WeatherFixcNode *node, std::int32_t index) {
    while (node && node->index != index)
        node = node->previous;
    return node;
}

void InsertWeatherFixcNode(WeatherFixcNode *previous, WeatherFixcNode *node, WeatherFixcNode *next) {
    LinkWeatherFixcNodes(previous, node);
    LinkWeatherFixcNodes(node, next);
}

// @verified - d
void DetachWeatherFixcNode(WeatherFixcNode *node) {
    WeatherFixcNode *const previous = GetPreviousWeatherFixcNode(node);
    WeatherFixcNode *const next = GetNextWeatherFixcNode(node);
    SplitWeatherFixcNodes(previous, node);
    SplitWeatherFixcNodes(node, next);
    LinkWeatherFixcNodes(previous, next);
}

// @verified - d
void LinkWeatherFixcNodes(WeatherFixcNode *first, WeatherFixcNode *second) {
    if (first)
        first->next = second;
    if (second)
        second->previous = first;
}

// @verified - d
void SplitWeatherFixcNodes(WeatherFixcNode *first, WeatherFixcNode *second) {
    if (first)
        first->next = 0;
    if (second)
        second->previous = 0;
}

WeatherFixcNode *GetFirstWeatherFixcNode(WeatherFixcNode *node) {
    if (!node)
        return 0;
    for (;;) {
        WeatherFixcNode *const previous = node->previous;
        if (!previous)
            break;
        node = previous;
    }
    return node;
}

// @verified - d
WeatherFixcNode *GetLastWeatherFixcNode(WeatherFixcNode *node) {
    if (!node)
        return 0;
    for (;;) {
        WeatherFixcNode *const next = node->next;
        if (!next)
            break;
        node = next;
    }
    return node;
}

// @verified - d
WeatherFixcNode *GetPreviousWeatherFixcNode(const WeatherFixcNode *node) {
    return node->previous;
}

// @verified - d
WeatherFixcNode *GetNextWeatherFixcNode(const WeatherFixcNode *node) {
    return node->next;
}

} // namespace s2
} // namespace shenmue

#endif
