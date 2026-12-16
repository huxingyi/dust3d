#ifndef DUST3D_APPLICATION_SKELETON_GRAPHICS_EDGE_ITEM_H_
#define DUST3D_APPLICATION_SKELETON_GRAPHICS_EDGE_ITEM_H_

#include "document.h"
#include "skeleton_graphics_node_item.h"
#include <QGraphicsPolygonItem>

class SkeletonGraphicsEdgeItem : public QGraphicsPolygonItem {
public:
    SkeletonGraphicsEdgeItem();
    void setRotated(bool rotated);
    void setEndpoints(SkeletonGraphicsNodeItem* first, SkeletonGraphicsNodeItem* second);
    SkeletonGraphicsNodeItem* firstItem();
    SkeletonGraphicsNodeItem* secondItem();
    void updateAppearance();
    void updateShape();
    void updateStyle();
    dust3d::Uuid id();
    void setId(dust3d::Uuid id);
    Document::Profile profile();
    void setStyle(SkeletonGraphicsItemStyle style);
    void setDeactivated(bool deactivated);
    void reverse();
    bool deactivated();

private:
    dust3d::Uuid m_uuid;
    SkeletonGraphicsNodeItem* m_firstItem;
    SkeletonGraphicsNodeItem* m_secondItem;
    QPolygonF m_selectionPolygon;
    SkeletonGraphicsItemStyle m_style = SkeletonGraphicsItemStyle::Unselected;
    Document::Profile m_profile = Document::Profile::Unknown;
    bool m_deactivated = false;
    bool m_rotated = false;
};

#endif
