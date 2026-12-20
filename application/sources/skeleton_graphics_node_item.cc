#include "skeleton_graphics_node_item.h"
#include "theme.h"

SkeletonGraphicsNodeItem::SkeletonGraphicsNodeItem(Document::Profile profile)
    : m_profile(profile)
    , m_markColor(Qt::transparent)
    , m_deactivated(false)
    , m_rotated(false)
{
    setData(0, "node");
    setRadius(32);
}

void SkeletonGraphicsNodeItem::setRotated(bool rotated)
{
    m_rotated = rotated;
}

void SkeletonGraphicsNodeItem::updateAppearance()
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
    float markAlpha = 0;
    switch (m_style) {
    case SkeletonGraphicsItemStyle::Unselected:
        penColor.setAlphaF(Theme::normalAlpha);
        penWidth = 1;
        fillColor.setAlphaF(0);
        markAlpha = Theme::fillAlpha * 1.5;
        break;
    case SkeletonGraphicsItemStyle::UnselectedHovered:
        penColor.setAlphaF(Theme::hoveredBorderAlpha);
        penWidth = 1;
        fillColor.setAlphaF(Theme::hoveredFillAlpha);
        markAlpha = Theme::fillAlpha * 4;
        break;
    case SkeletonGraphicsItemStyle::Selected:
        penColor.setAlphaF(Theme::checkedAlpha);
        penWidth = 1;
        fillColor.setAlphaF(Theme::selectedFillAlpha);
        markAlpha = Theme::fillAlpha * 4;
        break;
    case SkeletonGraphicsItemStyle::SelectedHovered:
        penColor.setAlphaF(Theme::checkedAlpha);
        penWidth = 1;
        fillColor.setAlphaF(Theme::selectedHoveredFillAlpha);
        markAlpha = Theme::fillAlpha * 4;
        break;
    case SkeletonGraphicsItemStyle::Focused:
        penColor.setAlphaF(Theme::checkedAlpha);
        penWidth = Theme::focusedBorderWidth;
        fillColor.setAlphaF(Theme::focusedFillAlpha);
        markAlpha = Theme::fillAlpha * 4;
        break;
    case SkeletonGraphicsItemStyle::FocusedHovered:
        penColor.setAlphaF(Theme::checkedAlpha);
        penWidth = Theme::focusedBorderWidth;
        fillColor.setAlphaF(Theme::focusedHoveredFillAlpha);
        markAlpha = Theme::fillAlpha * 4;
        break;
    }

    QPen pen(penColor);
    pen.setCosmetic(true);
    pen.setWidthF(penWidth);
    setPen(pen);

    if (m_markColor == Qt::transparent) {
        setBrush(QBrush(fillColor, Qt::SolidPattern));
    } else {
        QColor markColor = m_markColor;
        markColor.setAlphaF(markAlpha);
        setBrush(QBrush(markColor, Qt::Dense4Pattern));
    }
}

void SkeletonGraphicsNodeItem::setOrigin(QPointF point)
{
    QPointF moveBy = point - origin();
    QRectF newRect = rect();
    newRect.adjust(moveBy.x(), moveBy.y(), moveBy.x(), moveBy.y());
    setRect(newRect);
    updateAppearance();
}

QPointF SkeletonGraphicsNodeItem::origin()
{
    return QPointF(rect().x() + rect().width() / 2,
        rect().y() + rect().height() / 2);
}

float SkeletonGraphicsNodeItem::radius()
{
    return rect().width() / 2;
}

void SkeletonGraphicsNodeItem::setRadius(float radius)
{
    if (radius < 1)
        radius = 1;
    QPointF oldOrigin = origin();
    setRect(oldOrigin.x() - radius, oldOrigin.y() - radius,
        radius * 2, radius * 2);
    updateAppearance();
}

void SkeletonGraphicsNodeItem::setMarkColor(QColor color)
{
    m_markColor = color;
    updateAppearance();
}

Document::Profile SkeletonGraphicsNodeItem::profile()
{
    return m_profile;
}

dust3d::Uuid SkeletonGraphicsNodeItem::id()
{
    return m_uuid;
}

void SkeletonGraphicsNodeItem::setId(dust3d::Uuid id)
{
    m_uuid = id;
}

void SkeletonGraphicsNodeItem::setStyle(SkeletonGraphicsItemStyle style)
{
    if (m_style == style)
        return;
    m_style = style;
    updateAppearance();
}

void SkeletonGraphicsNodeItem::setDeactivated(bool deactivated)
{
    m_deactivated = deactivated;
    updateAppearance();
}

bool SkeletonGraphicsNodeItem::deactivated()
{
    return m_deactivated;
}
