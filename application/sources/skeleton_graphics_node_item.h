#ifndef DUST3D_APPLICATION_SKELETON_NODE_ITEM_H_
#define DUST3D_APPLICATION_SKELETON_NODE_ITEM_H_

#include "document.h"
#include <QGraphicsEllipseItem>

enum class SkeletonGraphicsItemStyle {
    Normal,
    Hovered,
    Selected,
    Focused
};

class SkeletonGraphicsNodeItem : public QGraphicsEllipseItem {
public:
    SkeletonGraphicsNodeItem(Document::Profile profile = Document::Profile::Unknown);
    void setRotated(bool rotated);
    void updateAppearance();
    void setOrigin(QPointF point);
    QPointF origin();
    float radius();
    void setRadius(float radius);
    void setMarkColor(QColor color);
    Document::Profile profile();
    dust3d::Uuid id();
    void setId(dust3d::Uuid id);
    void setStyle(SkeletonGraphicsItemStyle style);
    void setDeactivated(bool deactivated);
    bool deactivated();

private:
    dust3d::Uuid m_uuid;
    Document::Profile m_profile = Document::Profile::Unknown;
    SkeletonGraphicsItemStyle m_style = SkeletonGraphicsItemStyle::Normal;
    QColor m_markColor;
    bool m_deactivated = false;
    bool m_rotated = false;
};

#endif
