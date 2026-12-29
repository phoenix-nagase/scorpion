#include "widget.h"

void setSelectionTransform(int i, short x, short y, short scaleX, short scaleY, int rotation) {
    MenuGraphic *graphic = gSelectionWidgets[i]->graphic;
    graphic->current.x = x;
    graphic->current.y = y;
    graphic->current.scaleX = scaleX;
    graphic->current.scaleY = scaleY;
    graphic->current.rotation = rotation;
}

void startSelectionTransform(int i, short ticks, short x, short y, short scaleX, short scaleY, int rotation) {
    SelectionWidget *widget = gSelectionWidgets[i];
    widget->mode = 0;
    widget->ticks = ticks;
    widget->x = x;
    widget->y = y;
    widget->scaleX = scaleX;
    widget->scaleY = scaleY;
    widget->rotation = rotation;
}

void startSelectionTransformAlt(int i, short ticks, short x, short y, short scaleX, short scaleY, int rotation) {
    SelectionWidget *widget = gSelectionWidgets[i];
    widget->mode = 1;
    widget->ticks = ticks;
    widget->x = x;
    widget->y = y;
    widget->scaleX = scaleX;
    widget->scaleY = scaleY;
    widget->rotation = rotation;
}

void stopSelectionTransform(int i) {
    SelectionWidget *widget = gSelectionWidgets[i];
    MenuGraphic *graphic = widget->graphic;
    widget->ticks = 0;
    graphic->delta.x = 0;
    graphic->delta.y = 0;
    graphic->delta.scaleX = 0;
    graphic->delta.scaleY = 0;
    graphic->delta.rotation = 0;
}

void resetSelectionTransform(int i) {
    SelectionWidget *widget = gSelectionWidgets[i];
    MenuGraphic *graphic;
    widget->ticks = 0;
    graphic = widget->graphic;
    graphic->current.scaleX = 4096;
    graphic->current.scaleY = 4096;
    graphic->current.rotation = 0;
    graphic->delta.x = 0;
    graphic->delta.y = 0;
    graphic->delta.scaleX = 0;
    graphic->delta.scaleY = 0;
    graphic->delta.rotation = 0;
}

void enableSelectionWidget(int i) {
    gSelectionWidgets[i]->enabled = 1;
}

void disableSelectionWidget(int i) {
    gSelectionWidgets[i]->enabled = 0;
}
