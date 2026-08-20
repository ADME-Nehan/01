#ifndef CALMNEST_UI_RENDERER_H
#define CALMNEST_UI_RENDERER_H

// The generated UI reference is retained under src/ui, but it is excluded from
// the default handover build because its generated EEZ dependencies are not
// complete in the repository snapshot. This wrapper keeps the architecture
// explicit without pretending the generated UI is currently build verified.

class UIRenderer {
public:
    void begin() {}
    void update() {}
};

#endif
