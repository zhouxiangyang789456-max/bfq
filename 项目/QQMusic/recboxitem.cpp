#include "recboxitem.h"
#include "ui_recboxitem.h"
#include <QDebug>
#include <QPropertyAnimation>
#include <QEvent>
#include <QFontMetrics>
#include <QSizePolicy>

RecBoxItem::RecBoxItem(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::RecBoxItem)
{
    ui->setupUi(this);

    // 推荐标题可能很长，固定卡片宽度避免把整行布局撑偏
    setFixedSize(150, 200);
    ui->recBoxItemText->setFixedWidth(150);
    ui->recBoxItemText->setFixedHeight(42);
    ui->recBoxItemText->setWordWrap(true);
    ui->recBoxItemText->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Preferred);
    ui->recBoxItemText->setAlignment(Qt::AlignCenter);

    ui->musicImageBox->installEventFilter(this);
}

RecBoxItem::~RecBoxItem()
{
    delete ui;
}

void RecBoxItem::setRecText(const QString &text)
{
    ui->recBoxItemText->setText(text);
    ui->recBoxItemText->setToolTip(text);
}

void RecBoxItem::setRecImage(const QString &imagePath)
{
    QString style = "background-image:url("+imagePath+");";
    ui->recMusicImage->setStyleSheet(style);
}

void RecBoxItem::setRecommendPayload(const QString &query, const QString &musicId, const QString &targetUrl)
{
    recommendQuery = query;
    recommendMusicId = musicId;
    recommendTargetUrl = targetUrl;
}

void RecBoxItem::mouseReleaseEvent(QMouseEvent *event)
{
    if(event->button() == Qt::LeftButton && !recommendQuery.trimmed().isEmpty())
    {
        emit recommendClicked(recommendQuery.trimmed(), recommendMusicId, recommendTargetUrl.trimmed());
    }
    QWidget::mouseReleaseEvent(event);
}

bool RecBoxItem::eventFilter(QObject *watched, QEvent *event)
{
    if(watched == ui->musicImageBox)
    {
        if(QEvent::Enter == event->type())
        {
            // 添加图片上移动画
            QPropertyAnimation* animation = new QPropertyAnimation(ui->musicImageBox, "geometry");
            animation->setDuration(150);
            animation->setStartValue(QRect(9,9, ui->musicImageBox->width(), ui->musicImageBox->height()));
            animation->setEndValue(QRect(9, 0, ui->musicImageBox->width(), ui->musicImageBox->height()));
            animation->start();

            connect(animation, &QPropertyAnimation::finished, this, [=](){
                delete animation;
            });
        }
        else if(QEvent::Leave == event->type())
        {
            // 添加图标下移动画
            QPropertyAnimation* animation = new QPropertyAnimation(ui->musicImageBox, "geometry");
            animation->setDuration(150);
            animation->setStartValue(QRect(9,0, ui->musicImageBox->width(), ui->musicImageBox->height()));
            animation->setEndValue(QRect(9, 9, ui->musicImageBox->width(), ui->musicImageBox->height()));
            animation->start();

            connect(animation, &QPropertyAnimation::finished, this, [=](){
                delete animation;
            });
        }

        return true;
    }

    return QObject::eventFilter(watched, event);
}
