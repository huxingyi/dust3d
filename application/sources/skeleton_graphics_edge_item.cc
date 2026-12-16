#include "skeleton_graphics_edge_item.h"
#include "skeleton_graphics_node_item.h"
#include "theme.h"

SkeletonGraphicsEdgeItem::SkeletonGraphicsEdgeItem()
    : m_firstItem(nullptr)
    , m_secondItem(nullptr)
    , m_profile(Document::Profile::Unknown)
    , m_deactivated(false)
    , m_rotated(false)
{
    setData(0, "edge");
}

void SkeletonGraphicsEdgeItem::setRotated(bool rotated)
{
    m_rotated = rotated;
}

void SkeletonGraphicsEdgeItem::setEndpoints(SkeletonGraphicsNodeItem* first, SkeletonGraphicsNodeItem* second)
{
    m_firstItem = first;
    m_secondItem = second;
    updateAppearance();
}

SkeletonGraphicsNodeItem* SkeletonGraphicsEdgeItem::firstItem()
{
    return m_firstItem;
}

SkeletonGraphicsNodeItem* SkeletonGraphicsEdgeItem::secondItem()
{
    return m_secondItem;
}

void SkeletonGraphicsEdgeItem::updateAppearance()
{
    updateShape();
    updateStyle();
}

void SkeletonGraphicsEdgeItem::updateShape()
{
    if (nullptr == m_firstItem || nullptr == m_secondItem)
        return;

    m_profile = m_firstItem->profile();

    QLineF line(m_firstItem->origin(), m_secondItem->origin());

    QPolygonF polygon;
    float radAngle = line.angle() * M_PI / 180;
    float dx = 2 * sin(radAngle);
    float dy = 2 * cos(radAngle);
    QPointF offset1 = QPointF(dx, dy);
    QPointF offset2 = QPointF(-dx, -dy);
    //polygon << line.p1() + offset1 << line.p1() + offset2 << line.p2() + offset2 << line.p2() + offset1;
    polygon << line.p1() + offset1 << line.p1() + offset2 << line.p2();
    setPolygon(polygon);
}

void SkeletonGraphicsEdgeItem::updateStyle()
{
    QColor color = Qt::gray;

    if (!m_deactivated) {
        switch (m_profile) {
        case Document::Profile::Unknown:
            break;
        case Document::Profile::Main:
            color = m_rotated ? Theme::blue : Theme::red;
            break;
        case Document::Profile::Side:
            color = Theme::green;
            break;
        }
    }

    QColor penColor = color;
    float penWidth = 1;
    QColor fillColor = color;
    switch (m_style) {
    case SkeletonGraphicsItemStyle::Unselected:
        penColor.setAlphaF(Theme::normalAlpha);
        penWidth = 1;
        fillColor.setAlphaF(0);
        break;
    case SkeletonGraphicsItemStyle::UnselectedHovered:
        penColor.setAlphaF(Theme::hoveredBorderAlpha);
        penWidth = 1;
        fillColor.setAlphaF(Theme::hoveredFillAlpha);
        break;
    case SkeletonGraphicsItemStyle::Selected:
        penColor.setAlphaF(Theme::checkedAlpha);
        penWidth = 1;
        fillColor.setAlphaF(Theme::selectedFillAlpha);
        break;
    case SkeletonGraphicsItemStyle::SelectedHovered:
        penColor.setAlphaF(Theme::checkedAlpha);
        penWidth = 1;
        fillColor.setAlphaF(Theme::selectedHoveredFillAlpha);
        break;
    case SkeletonGraphicsItemStyle::Focused:
        penColor.setAlphaF(Theme::checkedAlpha);
        penWidth = Theme::focusedBorderWidth;
        fillColor.setAlphaF(Theme::focusedFillAlpha);
        break;
    case SkeletonGraphicsItemStyle::FocusedHovered:
        penColor.setAlphaF(Theme::checkedAlpha);
        penWidth = Theme::focusedBorderWidth;
        fillColor.setAlphaF(Theme::focusedHoveredFillAlpha);
        break;
    }

    QPen pen(penColor);
    pen.setCosmetic(true);
    pen.setWidthF(penWidth);
    setPen(pen);
    setBrush(QBrush(fillColor, Qt::SolidPattern));
}

dust3d::Uuid SkeletonGraphicsEdgeItem::id()
{
    return m_uuid;
}

void SkeletonGraphicsEdgeItem::setId(dust3d::Uuid id)
{
    m_uuid = id;
}

Document::Profile SkeletonGraphicsEdgeItem::profile()
{
    return m_profile;
}

void SkeletonGraphicsEdgeItem::setStyle(SkeletonGraphicsItemStyle style)
{
    if (m_style == style)
        return;
    m_style = style;
    updateStyle();
}

void SkeletonGraphicsEdgeItem::setDeactivated(bool deactivated)
{
    m_deactivated = deactivated;
    updateStyle();
}

void SkeletonGraphicsEdgeItem::reverse()
{
    std::swap(m_firstItem, m_secondItem);
    updateShape();
}

bool SkeletonGraphicsEdgeItem::deactivated()
{
    return m_deactivated;
}
