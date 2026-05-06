#ifndef QQMUSIC_H
#define QQMUSIC_H

#include <QWidget>
#include "volumetool.h"
#include "btform.h"
#include "musiclist.h"
#include "commonpage.h"
#include "lrcpage.h"
#include <QMediaPlayer>
#include <QMediaPlaylist>
#include <QPropertyAnimation>
#include <QSqlDatabase>
#include <QMap>
#include <QVector>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QUrl>
#include <QLineEdit>
#include <QPushButton>
#include <QListWidget>
#include <QLabel>
#include <QSlider>
class QSplitter;
#include <QByteArray>
#include <QProcess>
#include <QJsonArray>
#include <QFutureWatcher>
class QVideoWidget;
class QButtonGroup;



QT_BEGIN_NAMESPACE
namespace Ui { class QQMusic; }
QT_END_NAMESPACE

class QQMusic : public QWidget
{
    Q_OBJECT

public:
    QQMusic(QWidget *parent = nullptr);
    ~QQMusic();

    void initUi();

    void initSqlite();

    void initMusicList();

    void initPlayer();

    QJsonArray randomPiction();
    QJsonArray generateRecommendData(int takeCount);
    QStringList buildRecommendKeywords();
    void startOnlineRecommendRefresh(bool forceRefresh = false);
    QJsonArray fetchOnlineRecommendData(int takeCount);
    bool requestItunesSongsJson(const QString& keyword, int limit, QByteArray& responseBody, QString* errorMessage = nullptr);
    QJsonArray generateCategoryData() const;
    void refreshRecommendModule();
    void recordUserBehavior(const QString& musicId, const QString& behaviorType, double weight, const QString& extraInfo = QString());
    void openThirdPartyMusicPage(const QString& keyword);
    double calcMusicSimilarity(const Music& a, const Music& b) const;
    void applySkinTheme();
    void applySidebarLayoutStyle();

    void connectSignalAndSlots();
    void applySearchFilter();
    void setupOnlineSearchPage();
    void setupMvPage();
    void setupSkinPage();
    void playMvAtIndex(int index);
    void loadMvListFromDB();
    void persistMvPathToDB(const QString& localPath);
    void executeOnlineSearch();
    bool executeOnlineSearchByCurl(const QString& keyword, QString* errorMessage = nullptr);
    bool executeOnlineSearchByPowerShell(const QString& keyword, QString* errorMessage = nullptr);
    void applyOnlineSearchResultJson(const QByteArray& body);

    void updateBtformAnimal();

    void onQQMusicQuit();

protected:
    void mouseMoveEvent(QMouseEvent *event);
    void mousePressEvent(QMouseEvent *event);


private slots:
    void on_quit_clicked();
    void onBtFormClick(int pageId);
    void updateLikeMusicAndPage(bool isLike, const QString& musicId);

    void on_volume_clicked();

    void on_addLocal_clicked();

    void onLrcWordClicked();

    // 播放控制区的槽函数
    // 播放按钮：歌曲在播放和暂停之间切换
    void onPlayMusic();

    // 上一曲
    void onPlayUpClicked();

    // 下一曲
    void onPlayDownClicked();

    // 播放模式设置
    void onPlaybackModeClicked();

    void onPlayAll(PageType pageType);   // 播放所有按钮发射信号对应的槽函数
    void playAllMusicOfCommonPage(CommonPage* page, int index);
    void playMusicByIndex(CommonPage* page, int index);

    // VolumeTool类中setMusicMuted信号对应的槽函数
    void setPlayerMuted(bool isMuted);

    // VolumeTool类中setMusicVolume信号对应的槽函数
    void setPlayerVolume(int volume);


    // QMediaPlayer中stateChanged信号对应槽函数
    void onPlayerStateChanged();
    void onPlaybackModeChanged(QMediaPlaylist::PlaybackMode playbackMode);
    void onCurrentIndexChanged(int index);   // playlist中播放源发生改变，index表示正在播放的媒体索引

    void onDurationChanged(qint64 duration);  // 媒体切换，播放时间也会改变
    void onPositionChanged(qint64 position);  // 播放进度发生改变
    void onMusicSliderChanged(float ration);  // 进度条改变需要播放时间跟着修改
    void onMetaDataAvailableChanged(bool available);  // 元数据发生改变时
    void on_skin_clicked();

    void on_min_clicked();
    void onRecItemClicked(const QString& query, const QString& musicId, const QString& targetUrl);
    void on_onlineMusicBtn_clicked();
    void onRefreshRecommendClicked();
    void onOnlineRecommendReady();
    void onOnlineSearchFinished(QNetworkReply* reply);
    void onMvMediaStatusChanged(QMediaPlayer::MediaStatus status);
    void onMvVideoAvailableChanged(bool available);
    void onMvPlayerError(QMediaPlayer::Error error);
    void onSkinThemeSelected(int themeIndex);
    void onDeleteCurrentItemClicked();

private:
    Ui::QQMusic *ui;

    QPoint  dragPos;

    QSqlDatabase sqlite;
    MusicList musicList;   // 程序用来组织歌曲文件

    VolumeTool* volumeTool;

    LrcPage* lrcPage;
    QPropertyAnimation* lrcPageAnimal;

    QMediaPlayer* player;      // 专门用来播放控制
    QMediaPlaylist* playList;   // 专门用来管理播放源，包含一些播放模式设置等

    CommonPage* currentPage;  // 记录当前正在播放的commonPage页面
    int currentIndex;         // 记录当前正在播放歌曲在媒体列表中的索引

    qint64 totalTime;         // 记录媒体源的总时间
    bool isDrag;
    QString searchKeyword;
    int currentSkinTheme;

    struct OnlineMusicItem
    {
        QString title;
        QString artist;
        QString album;
        QUrl targetUrl;
    };

    BtForm* onlineSearchBt;
    BtForm* mvBt;
    BtForm* skinBt;
    QWidget* onlineSearchPage;
    QWidget* mvPage;
    QWidget* skinPage;
    QLineEdit* onlineSearchEdit;
    QPushButton* onlineSearchBtn;
    QPushButton* deleteItemBtn;
    QListWidget* onlineResultList;
    QLabel* onlineStatusLabel;
    QLabel* mvHintLabel;
    QVideoWidget* mvVideoWidget;
    QListWidget* mvListWidget;
    QMediaPlayer* mvPlayer;
    QMediaPlaylist* mvPlayList;
    QVector<QUrl> mvUrls;
    bool isMvMode;
    int currentMvIndex;
    bool mvVideoAvailable;
    bool mvSeeking;
    QVector<OnlineMusicItem> onlineResultItems;
    QNetworkAccessManager* onlineSearchManager;
    QJsonArray onlineRecommendCache;
    QDateTime onlineRecommendCacheTime;
    QPushButton* refreshRecommendBtn;
    QFutureWatcher<QJsonArray>* recommendWatcher;
    bool recommendLoading;
};
#endif // QQMUSIC_H
