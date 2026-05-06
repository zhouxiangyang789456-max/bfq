#ifndef RECBOXITEM_H
#define RECBOXITEM_H

#include <QWidget>
#include <QMouseEvent>

namespace Ui {
class RecBoxItem;
}

class RecBoxItem : public QWidget
{
    Q_OBJECT

public:
    explicit RecBoxItem(QWidget *parent = nullptr);
    ~RecBoxItem();

    // 设置推荐文本
    void setRecText(const QString& text);

    // 设置图片
    void setRecImage(const QString& imagePath);
    void setRecommendPayload(const QString& query, const QString& musicId = QString(), const QString& targetUrl = QString());

signals:
    void recommendClicked(const QString& query, const QString& musicId, const QString& targetUrl);

protected:
    void mouseReleaseEvent(QMouseEvent *event) override;

public:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    Ui::RecBoxItem *ui;
    QString recommendQuery;
    QString recommendMusicId;
    QString recommendTargetUrl;
};

#endif // RECBOXITEM_H
