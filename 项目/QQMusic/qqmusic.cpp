#include "qqmusic.h"
#include "ui_qqmusic.h"

#include <QMouseEvent>
#include <QDebug>

#include <QGraphicsDropShadowEffect>
#include <QJsonObject>
#include <QJsonArray>
#include <QFileDialog>
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlError>
#include <QSystemTrayIcon>
#include <QMenu>
#include <QDesktopServices>
#include <QUrlQuery>
#include <QDateTime>
#include <QRegularExpression>
#include <QJsonDocument>
#include <QNetworkRequest>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QListWidgetItem>
#include <QSslSocket>
#include <QProcess>
#include <QStandardPaths>
#include <QDir>
#include <QFileInfo>
#include <QFile>
#include <QTimer>
#include <QCryptographicHash>
#include <QtConcurrent>
#include <QVideoWidget>
#include <QButtonGroup>
#include <QSettings>
#include <algorithm>



QQMusic::QQMusic(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::QQMusic)
    , currentIndex(-1)
    , searchKeyword("")
    , currentSkinTheme(0)
    , onlineSearchBt(nullptr)
    , mvBt(nullptr)
    , skinBt(nullptr)
    , onlineSearchPage(nullptr)
    , mvPage(nullptr)
    , skinPage(nullptr)
    , onlineSearchEdit(nullptr)
    , onlineSearchBtn(nullptr)
    , deleteItemBtn(nullptr)
    , onlineResultList(nullptr)
    , onlineStatusLabel(nullptr)
    , mvHintLabel(nullptr)
    , mvVideoWidget(nullptr)
    , mvListWidget(nullptr)
    , mvPlayer(nullptr)
    , mvPlayList(nullptr)
    , isMvMode(false)
    , currentMvIndex(-1)
    , mvVideoAvailable(false)
    , onlineSearchManager(nullptr)
    , refreshRecommendBtn(nullptr)
    , recommendWatcher(new QFutureWatcher<QJsonArray>(this))
    , recommendLoading(false)
{
    ui->setupUi(this);

    initUi();

    initSqlite();

    initPlayer();

    initMusicList();

    connectSignalAndSlots();
}

QQMusic::~QQMusic()
{
    delete ui;
}

void QQMusic::initUi()
{
    this->setWindowFlag(Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setWindowIcon(QIcon(":/images/tubiao.png"));
    ui->max->setEnabled(false);

    // 添加系统托盘
    QSystemTrayIcon* trayIcon = new QSystemTrayIcon(this);
    trayIcon->setIcon(QIcon(":/images/tubiao.png"));
    trayIcon->show();
    // 托盘添加菜单
    QMenu* trayMenu = new QMenu();
    trayMenu->addAction("显示", this, &QWidget::showNormal);
    trayMenu->addAction("退出", this, &QQMusic::onQQMusicQuit);
    trayIcon->setContextMenu(trayMenu);

    // 窗口添加阴影效果
    QGraphicsDropShadowEffect* shadowEffect = new QGraphicsDropShadowEffect(this);

    shadowEffect->setOffset(0, 0);
    shadowEffect->setColor("#000000");   // 黑色
    shadowEffect->setBlurRadius(10);
    this->setGraphicsEffect(shadowEffect);

    // 设置BtForm图标 & 文本信息
    ui->rec->setIconAndText(":/images/rec.png", "推荐", 0);

    ui->like->setIconAndText(":/images/like.png", "我喜欢", 3);
    ui->local->setIconAndText(":/images/local.png", "音乐馆", 4);
    ui->recent->setIconAndText(":/images/recent.png", "最近播放", 5);
    setupOnlineSearchPage();
    setupMvPage();
    setupSkinPage();

    // 将localPage设置为当前页面
    ui->stackedWidget->setCurrentIndex(4);
    currentPage = ui->localPage;
    // 本地下载BtForm动画默认显示
    ui->local->showAnimal(true);

    // 初始化推荐页面
    srand(time(NULL));
    ui->recMusicBox->initRecBoxUi(randomPiction(), 1);
    ui->supplyMuscBox->initRecBoxUi(randomPiction(), 2);

    // 设置CommonPage的信息
    ui->likePage->setCommonPageUI("我喜欢", ":/images/ilikebg.png");
    ui->localPage->setCommonPageUI("本地音乐", ":/images/localbg.png");
    ui->recentPage->setCommonPageUI("最近播放", ":/images/recentbg.png");

    // 播放控制区按钮图标设定
    ui->play->setIcon(QIcon(":/images/play_2.png"));
    ui->playMode->setIcon(QIcon(":/images/shuffle_2.png"));
    ui->lineEdit->setPlaceholderText("搜索歌曲/歌手/专辑");
    refreshRecommendBtn = new QPushButton("换一批推荐", this);
    refreshRecommendBtn->setMinimumHeight(28);
    refreshRecommendBtn->setStyleSheet("QPushButton{border:1px solid #D0D0D0;border-radius:4px;background:#F3F3F3;padding:2px 8px;}"
                                        "QPushButton:hover{background:#E9E9E9;}");
    if(ui->verticalLayout_8)
    {
        ui->verticalLayout_8->insertWidget(2, refreshRecommendBtn, 0, Qt::AlignRight);
    }

    deleteItemBtn = new QPushButton("-", this);
    deleteItemBtn->setToolTip("删除当前选中项（本地音乐/MV）");
    deleteItemBtn->setMinimumSize(30, 30);
    deleteItemBtn->setMaximumSize(30, 30);
    deleteItemBtn->setStyleSheet("QPushButton{border:none;font-size:22px;font-weight:700;color:#555555;}"
                                 "QPushButton:hover{background-color:rgba(220,220,220,0.5);}");
    if(ui->horizontalLayout_8)
    {
        ui->horizontalLayout_8->addWidget(deleteItemBtn);
    }

    volumeTool = new VolumeTool(this);

    // 实例化LrcWord对象
    lrcPage = new LrcPage(this);
    lrcPage->setGeometry(10, 10, lrcPage->width(), lrcPage->height());
    lrcPage->hide();

    // 初始化上移动画对象
    lrcPageAnimal = new QPropertyAnimation(lrcPage, "geometry", this);
    lrcPageAnimal->setDuration(500);
    lrcPageAnimal->setStartValue(QRect(10, 10+lrcPage->height(), lrcPage->width(), lrcPage->height()));
    lrcPageAnimal->setEndValue(QRect(10, 10, lrcPage->width(), lrcPage->height()));

    QSettings settings("QQMusic", "QQMusicDesktop");
    currentSkinTheme = settings.value("skin/themeIndex", 0).toInt();
    if(currentSkinTheme < 0 || currentSkinTheme > 2)
    {
        currentSkinTheme = 0;
    }
    applySkinTheme();
    applySidebarLayoutStyle();
}

void QQMusic::initSqlite()
{
    // 1. 进行数据库驱动加载
    QSqlDatabase sqlite = QSqlDatabase::addDatabase("QSQLITE");

    // 2. 设置数据库名称
    sqlite.setDatabaseName("QQMusic.db");

    // 3. 打开
    if(!sqlite.open())
    {
        QMessageBox::critical(this, "QQMusic", "数据库打开失败!!!");
        return;
    }

    qDebug()<<"QQMusic数据库连接成功";

    // 4. 创建表
    QString sql = "CREATE TABLE IF NOT EXISTS MusicInfo(\
                      id INTEGER PRIMARY KEY AUTOINCREMENT,\
                      musicId varchar(50) UNIQUE,\
                      musicName varchar(50),\
                      musicSinger varchar(50), \
                      albumName varchar(50),\
                      musicUrl varchar(256),\
                      duration BIGINT,\
                      isLike INTEGER,\
                      isHistory INTEGER)";

    QSqlQuery query;
    if(!query.exec(sql))
    {
        QMessageBox::critical(this, "QQMusic", "初始化错误!!!");
        return;
    }

    qDebug()<<"QQMusic表创建成功!!!";

    QString behaviorSql = "CREATE TABLE IF NOT EXISTS UserBehavior(\
                           id INTEGER PRIMARY KEY AUTOINCREMENT,\
                           musicId varchar(50),\
                           behaviorType varchar(30),\
                           weight REAL,\
                           extraInfo varchar(256),\
                           createdAt DATETIME DEFAULT CURRENT_TIMESTAMP)";
    if(!query.exec(behaviorSql))
    {
        qDebug()<<"UserBehavior表创建失败:"<<query.lastError().text();
    }

    QString mvSql = "CREATE TABLE IF NOT EXISTS MvInfo(\
                       id INTEGER PRIMARY KEY AUTOINCREMENT,\
                       mvPath varchar(512) UNIQUE,\
                       createdAt DATETIME DEFAULT CURRENT_TIMESTAMP)";
    if(!query.exec(mvSql))
    {
        qDebug()<<"MvInfo表创建失败:"<<query.lastError().text();
    }
}

void QQMusic::setupOnlineSearchPage()
{
    onlineSearchManager = new QNetworkAccessManager(this);

    onlineSearchBt = new BtForm(this);
    onlineSearchBt->setIconAndText(":/images/rec.png", "在线搜索", 6);
    if(ui->myMusic->layout())
    {
        ui->myMusic->layout()->addWidget(onlineSearchBt);
    }

    onlineSearchPage = new QWidget(this);
    QVBoxLayout* rootLayout = new QVBoxLayout(onlineSearchPage);
    rootLayout->setContentsMargins(20, 20, 20, 20);
    rootLayout->setSpacing(12);

    QLabel* title = new QLabel("在线音乐搜索", onlineSearchPage);
    title->setStyleSheet("font-size:20px;font-weight:600;");
    rootLayout->addWidget(title);

    QHBoxLayout* searchLayout = new QHBoxLayout();
    onlineSearchEdit = new QLineEdit(onlineSearchPage);
    onlineSearchEdit->setPlaceholderText("输入歌曲名/歌手名，回车开始搜索");
    onlineSearchEdit->setMinimumHeight(36);
    onlineSearchBtn = new QPushButton("搜索", onlineSearchPage);
    onlineSearchBtn->setMinimumSize(90, 36);
    searchLayout->addWidget(onlineSearchEdit);
    searchLayout->addWidget(onlineSearchBtn);
    rootLayout->addLayout(searchLayout);

    onlineStatusLabel = new QLabel("请输入关键词后搜索，双击结果可跳转查看。", onlineSearchPage);
    rootLayout->addWidget(onlineStatusLabel);

    onlineResultList = new QListWidget(onlineSearchPage);
    onlineResultList->setSelectionMode(QAbstractItemView::SingleSelection);
    rootLayout->addWidget(onlineResultList, 1);

    ui->stackedWidget->addWidget(onlineSearchPage);
}

void QQMusic::setupMvPage()
{
    mvBt = new BtForm(this);
    mvBt->setIconAndText(":/images/local.png", "MV播放", 7);
    if(ui->myMusic->layout())
    {
        ui->myMusic->layout()->addWidget(mvBt);
    }

    mvPage = new QWidget(this);
    QVBoxLayout* root = new QVBoxLayout(mvPage);
    root->setContentsMargins(8, 8, 8, 8);
    root->setSpacing(6);

    QHBoxLayout* topBar = new QHBoxLayout();
    mvHintLabel = new QLabel("先添加MV，再用底部播放控件操作。", mvPage);
    topBar->addWidget(mvHintLabel, 1);
    root->addLayout(topBar);

    QHBoxLayout* contentLayout = new QHBoxLayout();
    contentLayout->setSpacing(8);

    mvListWidget = new QListWidget(mvPage);
    mvListWidget->setMinimumWidth(260);
    mvListWidget->setMaximumWidth(420);

    mvVideoWidget = new QVideoWidget(mvPage);
    mvVideoWidget->setStyleSheet("background-color:#000000;");
    mvVideoWidget->setMinimumHeight(320);
    mvVideoWidget->setAttribute(Qt::WA_NativeWindow, true);
    mvVideoWidget->setMinimumWidth(520);

    contentLayout->addWidget(mvListWidget, 1);
    contentLayout->addWidget(mvVideoWidget, 4);
    root->addLayout(contentLayout, 1);

    mvPlayer = new QMediaPlayer(this);
    mvPlayList = new QMediaPlaylist(this);
    mvPlayer->setPlaylist(mvPlayList);
    mvPlayer->setVideoOutput(mvVideoWidget);
    mvPlayer->setVolume(50);
    connect(mvPlayer, &QMediaPlayer::mediaStatusChanged, this, &QQMusic::onMvMediaStatusChanged);
    connect(mvPlayer, &QMediaPlayer::videoAvailableChanged, this, &QQMusic::onMvVideoAvailableChanged);
    connect(mvPlayer, QOverload<QMediaPlayer::Error>::of(&QMediaPlayer::error), this, &QQMusic::onMvPlayerError);
    ui->stackedWidget->addWidget(mvPage);
}

void QQMusic::setupSkinPage()
{
    skinBt = new BtForm(this);
    skinBt->setIconAndText(":/images/skin.png", "换肤", 8);
    if(ui->verticalLayout_3)
    {
        // 放在左侧最底部：利用底部弹簧把按钮压到底
        ui->verticalLayout_3->addWidget(skinBt);
    }

    skinPage = new QWidget(this);
    QVBoxLayout* rootLayout = new QVBoxLayout(skinPage);
    rootLayout->setContentsMargins(20, 20, 20, 20);
    rootLayout->setSpacing(12);

    QLabel* title = new QLabel("换肤中心", skinPage);
    title->setStyleSheet("font-size:20px;font-weight:600;");
    rootLayout->addWidget(title);

    QLabel* desc = new QLabel("选择一个皮肤作为背景图片：", skinPage);
    desc->setStyleSheet("color:#666666;");
    rootLayout->addWidget(desc);

    QHBoxLayout* skinLayout = new QHBoxLayout();
    skinLayout->setSpacing(16);
    QButtonGroup* skinGroup = new QButtonGroup(skinPage);

    struct SkinDef
    {
        int index;
        QString title;
        QString preview;
    };
    const QVector<SkinDef> skins = {
        {0, "清新风", ":/images/bg.png"},
        {1, "夜间风", ":/images/recentbg.png"},
        {2, "蓝调风", ":/images/ilikebg.png"}
    };

    for(const SkinDef& item : skins)
    {
        QPushButton* btn = new QPushButton(item.title, skinPage);
        btn->setCheckable(true);
        btn->setMinimumSize(220, 130);
        btn->setStyleSheet(QString("QPushButton{border:2px solid #D8D8D8;border-radius:10px;color:#FFFFFF;"
                                   "font-size:16px;font-weight:600;text-align:left;padding:12px;"
                                   "background-image:url(%1);background-position:center;background-repeat:no-repeat;}"
                                   "QPushButton:checked{border:3px solid #20C997;}").arg(item.preview));
        skinGroup->addButton(btn, item.index);
        skinLayout->addWidget(btn);
        if(item.index == currentSkinTheme)
        {
            btn->setChecked(true);
        }
    }

    connect(skinGroup, QOverload<int>::of(&QButtonGroup::buttonClicked), this, &QQMusic::onSkinThemeSelected);
    rootLayout->addLayout(skinLayout);
    rootLayout->addStretch(1);

    ui->stackedWidget->addWidget(skinPage);
}

void QQMusic::playMvAtIndex(int index)
{
    if(index < 0 || index >= mvUrls.size())
    {
        mvHintLabel->setText("没有可播放的MV。");
        return;
    }

    currentMvIndex = index;
    mvVideoAvailable = false;
    mvListWidget->setCurrentRow(index);
    mvVideoWidget->show();
    mvVideoWidget->raise();

    mvPlayer->stop();
    mvPlayer->setMedia(mvUrls[index]);
    mvPlayer->play();

    ui->musicName->setText(QFileInfo(mvUrls[index].toLocalFile()).fileName());
    ui->musicSinger->setText("本地MV");
    mvHintLabel->setText(QString("正在播放：%1（正在检测视频渲染...）").arg(QFileInfo(mvUrls[index].toLocalFile()).fileName()));

    QTimer::singleShot(1800, this, [this]()
    {
        if(!isMvMode || !mvPlayer)
        {
            return;
        }
        if(mvPlayer->state() == QMediaPlayer::PlayingState && !mvVideoAvailable)
        {
            const int row = mvListWidget ? mvListWidget->currentRow() : -1;
            if(row >= 0 && row < mvUrls.size())
            {
                mvHintLabel->setText("检测到仅音频无视频，可能是当前 Qt5 编解码不支持，已切到系统播放器。");
                const QString localPath = mvUrls[row].toLocalFile();
                if(!localPath.trimmed().isEmpty())
                {
                    QProcess::startDetached("cmd", QStringList() << "/c" << "start" << "" << QDir::toNativeSeparators(localPath));
                }
                else
                {
                    QDesktopServices::openUrl(mvUrls[row]);
                }
            }
            else
            {
                mvHintLabel->setText("检测到仅音频无视频，可能是当前 Qt5 编解码不支持。");
            }
        }
    });
}

void QQMusic::onMvMediaStatusChanged(QMediaPlayer::MediaStatus status)
{
    if(!isMvMode)
    {
        return;
    }

    if(status == QMediaPlayer::InvalidMedia)
    {
        mvHintLabel->setText("MV媒体无效，可能文件损坏或格式不支持。");
    }
    else if(status == QMediaPlayer::BufferedMedia && mvVideoAvailable)
    {
        mvHintLabel->setText("MV视频已就绪。");
    }
}

void QQMusic::onMvVideoAvailableChanged(bool available)
{
    mvVideoAvailable = available;
    if(!isMvMode)
    {
        return;
    }

    if(available)
    {
        mvHintLabel->setText("MV视频渲染正常。");
    }
}

void QQMusic::onMvPlayerError(QMediaPlayer::Error error)
{
    if(!isMvMode)
    {
        return;
    }
    QString errorCodeText = "UnknownError";
    switch(error)
    {
    case QMediaPlayer::NoError: errorCodeText = "NoError"; break;
    case QMediaPlayer::ResourceError: errorCodeText = "ResourceError"; break;
    case QMediaPlayer::FormatError: errorCodeText = "FormatError"; break;
    case QMediaPlayer::NetworkError: errorCodeText = "NetworkError"; break;
    case QMediaPlayer::AccessDeniedError: errorCodeText = "AccessDeniedError"; break;
    case QMediaPlayer::ServiceMissingError: errorCodeText = "ServiceMissingError"; break;
    case QMediaPlayer::MediaIsPlaylist: errorCodeText = "MediaIsPlaylist"; break;
    }

    const QString detail = mvPlayer && !mvPlayer->errorString().trimmed().isEmpty()
            ? mvPlayer->errorString()
            : "多媒体后端未返回详细信息（常见于当前Qt5编解码不支持）";
    mvHintLabel->setText(QString("MV播放错误：%1 - %2").arg(errorCodeText, detail));

    const int row = mvListWidget ? mvListWidget->currentRow() : -1;
    if(row >= 0 && row < mvUrls.size())
    {
        const QString localPath = mvUrls[row].toLocalFile();
        if(!localPath.trimmed().isEmpty())
        {
            QProcess::startDetached("cmd", QStringList() << "/c" << "start" << "" << QDir::toNativeSeparators(localPath));
        }
        else
        {
            QDesktopServices::openUrl(mvUrls[row]);
        }
    }
}

void QQMusic::initMusicList()
{
    musicList.readFromDB();
    loadMvListFromDB();

    ui->likePage->setMusicListType(PageType::LIKE_PAGE);
    ui->likePage->reFresh(musicList, searchKeyword);

    ui->localPage->setMusicListType(PageType::LOCAL_PAGE);
    ui->localPage->reFresh(musicList, searchKeyword);
    // 将localPage中的歌曲添加到媒体播放列表中
    ui->localPage->addMusicToPlaylist(musicList, playList);

    ui->recentPage->setMusicListType(PageType::HISTORY_PAGE);
    ui->recentPage->reFresh(musicList, searchKeyword);

    refreshRecommendModule();
    startOnlineRecommendRefresh(false);
}

void QQMusic::initPlayer()
{
    // 1. 初始化媒体播相关类对象
    player = new QMediaPlayer(this);
    playList = new QMediaPlaylist(this);

    // 2. 设置默认播放模式
    playList->setPlaybackMode(QMediaPlaylist::Random);

    // 3. 将播放列表设置到播放媒体对象中
    player->setPlaylist(playList);

    // 4. 设置默认的音量大小, 默认设置成20%
    player->setVolume(20);


    // 关联QMediaPlayer的信号
    connect(player, &QMediaPlayer::stateChanged, this, &QQMusic::onPlayerStateChanged);

    // 关联QMediaPlayer::durationChanged信号
    connect(player, &QMediaPlayer::durationChanged, this, &QQMusic::onDurationChanged);

    // 关联QMediaPlayer::positionChanged信号
    connect(player, &QMediaPlayer::positionChanged, this, &QQMusic::onPositionChanged);

    // 关联QMediaPlayer::metaDataAvailableChanged
    connect(player, &QMediaPlayer::metaDataAvailableChanged, this, &QQMusic::onMetaDataAvailableChanged);

    // 播放列表的模式放生改变时的信号槽关联
    connect(playList, &QMediaPlaylist::playbackModeChanged, this, &QQMusic::onPlaybackModeChanged);

    // 当playlist中播放源发生变化时
    connect(playList, &QMediaPlaylist::currentIndexChanged, this, &QQMusic::onCurrentIndexChanged);
    connect(player, QOverload<QMediaPlayer::Error>::of(&QMediaPlayer::error), this, [this](QMediaPlayer::Error err){
        if(err == QMediaPlayer::ResourceError)
        {
            const QMediaContent media = player->currentMedia();
            const QString localPath = media.canonicalUrl().toLocalFile();
            if(!localPath.trimmed().isEmpty() && !QFileInfo::exists(localPath))
            {
                QMessageBox::warning(this, "播放错误", QString("错误码: 1\n原因: 文件不存在或路径失效：\n%1").arg(localPath));
                playList->next();
                return;
            }
        }
        QString code = QString::number(static_cast<int>(err));
        QString detail = player->errorString().trimmed();
        if(detail.isEmpty())
        {
            detail = "播放器未返回详细错误信息（可能是编解码器不支持或媒体源无效）";
        }
        QMessageBox::warning(this, "播放错误", QString("错误码: %1\n原因: %2").arg(code, detail));
    });
}

QJsonArray QQMusic::randomPiction()
{
    // 推荐文本 + 推荐图片路径
    QVector<QString> vecImageName;
    vecImageName<<"001.png"<<"003.png"<<"004.png"<<"005.png"<<"006.png"<<"007.png"
                <<"008.png"<<"009.png"<<"010.png"<<"011.png"<<"012.png"<<"013.png"
                <<"014.png"<<"015.png"<<"016.png"<<"017.png"<<"018.png"<<"019.png"
                <<"020.png"<<"021.png"<<"022.png"<<"023.png"<<"024.png"<<"025.png"
                <<"026.png"<<"027.png"<<"028.png"<<"029.png"<<"030.png"<<"031.png"
                <<"032.png"<<"033.png"<<"034.png"<<"035.png"<<"036.png"<<"037.png"
                <<"038.png"<<"039.png"<<"040.png";

    std::random_shuffle(vecImageName.begin(), vecImageName.end());

    // 001.png
    // path: ":/images/rec/"+vecImageName[i];
    // text: "推荐-001"
    QJsonArray objArray;
    for(int i = 0; i < vecImageName.size(); ++i)
    {
        QJsonObject obj;
        obj.insert("path", ":/images/rec/"+vecImageName[i]);

        QString strText = QString("推荐-%1").arg(i, 3, 10, QChar('0'));
        obj.insert("text", strText);

        objArray.append(obj);

    }

    return objArray;
}

double QQMusic::calcMusicSimilarity(const Music &a, const Music &b) const
{
    auto splitTokens = [](const QString& value){
        QSet<QString> tokens;
        QString normalized = value.toLower();
        QStringList parts = normalized.split(QRegularExpression("[^\\w\\u4e00-\\u9fa5]+"), Qt::SkipEmptyParts);
        for(const auto& part : parts)
        {
            if(part.size() >= 2)
            {
                tokens.insert(part);
            }
        }
        return tokens;
    };

    QSet<QString> tokensA = splitTokens(a.getMusicName() + " " + a.getMusicSinger() + " " + a.getMusicAlbum());
    QSet<QString> tokensB = splitTokens(b.getMusicName() + " " + b.getMusicSinger() + " " + b.getMusicAlbum());
    if(tokensA.isEmpty() || tokensB.isEmpty())
    {
        return 0.0;
    }

    int inter = 0;
    for(const auto& token : tokensA)
    {
        if(tokensB.contains(token))
        {
            inter++;
        }
    }
    int uni = tokensA.size() + tokensB.size() - inter;
    if(uni <= 0)
    {
        return 0.0;
    }
    return static_cast<double>(inter) / static_cast<double>(uni);
}

QJsonArray QQMusic::generateRecommendData(int takeCount)
{
    QMap<QString, double> behaviorScoreMap;
    QSqlQuery scoreQuery;
    scoreQuery.prepare("SELECT musicId, SUM(weight) FROM UserBehavior WHERE musicId IS NOT NULL AND musicId != '' GROUP BY musicId");
    if(scoreQuery.exec())
    {
        while(scoreQuery.next())
        {
            behaviorScoreMap[scoreQuery.value(0).toString()] = scoreQuery.value(1).toDouble();
        }
    }

    QVector<Music> allMusic;
    QVector<Music> seedMusic;
    for(auto it = musicList.begin(); it != musicList.end(); ++it)
    {
        allMusic.push_back(*it);
        if(it->getIsLike() || it->getIsHistory())
        {
            seedMusic.push_back(*it);
        }
    }

    struct CandidateScore
    {
        Music music;
        double score;
    };

    QVector<CandidateScore> candidates;
    for(const auto& item : allMusic)
    {
        double behaviorScore = behaviorScoreMap.value(item.getMusicId(), 0.0);
        double simScore = 0.0;
        for(const auto& seed : seedMusic)
        {
            simScore = qMax(simScore, calcMusicSimilarity(item, seed));
        }

        double bonus = 0.0;
        if(item.getIsLike())
            bonus += 2.0;
        if(item.getIsHistory())
            bonus += 1.0;

        double finalScore = behaviorScore * 0.50 + simScore * 10.0 * 0.35 + bonus * 0.15;
        if(finalScore <= 0.0)
        {
            finalScore = simScore * 10.0 + 0.1;
        }
        candidates.push_back({item, finalScore});
    }

    std::sort(candidates.begin(), candidates.end(), [](const CandidateScore& a, const CandidateScore& b){
        return a.score > b.score;
    });

    QJsonArray images = randomPiction();
    QJsonArray result;
    QSet<QString> usedLocalDisplayTexts;
    int limit = qMin(takeCount, candidates.size());
    for(int i = 0; i < limit; ++i)
    {
        const QString title = QString("%1 - %2").arg(candidates[i].music.getMusicName(), candidates[i].music.getMusicSinger());
        const QString titleKey = title.toLower();
        if(usedLocalDisplayTexts.contains(titleKey))
        {
            continue;
        }
        QJsonObject rec;
        rec.insert("path", images[i % images.size()].toObject().value("path").toString());
        rec.insert("text", title);
        rec.insert("query", candidates[i].music.getMusicName());
        rec.insert("musicId", candidates[i].music.getMusicId());
        result.append(rec);
        usedLocalDisplayTexts.insert(titleKey);
        if(result.size() >= takeCount)
        {
            break;
        }
    }

    while(result.size() < takeCount && images.size() > 0)
    {
        QJsonObject rec = images[result.size() % images.size()].toObject();
        rec.insert("query", rec.value("text").toString());
        rec.insert("musicId", "");
        result.append(rec);
    }

    return result;
}

QStringList QQMusic::buildRecommendKeywords()
{
    QStringList keywordCandidates;
    keywordCandidates << "热门 华语" << "流行 热歌" << "抖音 热门";

    for(auto it = musicList.begin(); it != musicList.end(); ++it)
    {
        if(it->getIsLike() || it->getIsHistory())
        {
            keywordCandidates << it->getMusicName();
            keywordCandidates << it->getMusicSinger();
        }
    }

    QStringList uniqueKeywords;
    for(const auto& kw : keywordCandidates)
    {
        const QString normalized = kw.trimmed();
        if(normalized.size() < 2)
            continue;
        if(!uniqueKeywords.contains(normalized, Qt::CaseInsensitive))
            uniqueKeywords << normalized;
        if(uniqueKeywords.size() >= 8)
            break;
    }
    return uniqueKeywords;
}

void QQMusic::startOnlineRecommendRefresh(bool forceRefresh)
{
    if(recommendLoading)
    {
        return;
    }
    if(!forceRefresh && !onlineRecommendCache.isEmpty()
       && onlineRecommendCacheTime.isValid()
       && onlineRecommendCacheTime.secsTo(QDateTime::currentDateTime()) < 300)
    {
        ui->recMusicBox->setRecData(onlineRecommendCache);
        return;
    }

    recommendLoading = true;
    refreshRecommendBtn->setText("推荐加载中...");
    refreshRecommendBtn->setEnabled(false);
    const QStringList keywords = buildRecommendKeywords();
    const QJsonArray images = randomPiction();

    auto task = [=]() -> QJsonArray {
        struct OnlineCandidate
        {
            QString trackId;
            QString trackName;
            QString artistName;
            QString trackUrl;
            double score = 0.0;
        };

        QMap<QString, OnlineCandidate> candidateMap;
        for(int idx = 0; idx < keywords.size(); ++idx)
        {
            QByteArray body;
            QString err;
            // cannot use QObject parent in worker thread
            QUrl url("https://itunes.apple.com/search");
            QUrlQuery query;
            query.addQueryItem("term", keywords[idx]);
            query.addQueryItem("media", "music");
            query.addQueryItem("entity", "song");
            query.addQueryItem("limit", "10");
            url.setQuery(query);

            QString curlExe = QStandardPaths::findExecutable("curl.exe");
            if(curlExe.isEmpty()) curlExe = "C:/Windows/System32/curl.exe";
            QProcess curlProc;
            curlProc.start(curlExe, QStringList() << "--silent" << "--show-error" << "--fail" << "--location" << url.toString(QUrl::FullyEncoded));
            if(curlProc.waitForFinished(8000) && curlProc.exitStatus() == QProcess::NormalExit && curlProc.exitCode() == 0)
            {
                body = curlProc.readAllStandardOutput();
            }
            if(body.isEmpty())
                continue;

            QJsonParseError parseError;
            QJsonDocument doc = QJsonDocument::fromJson(body, &parseError);
            if(parseError.error != QJsonParseError::NoError || !doc.isObject())
                continue;

            const QJsonArray results = doc.object().value("results").toArray();
            for(const auto& value : results)
            {
                const QJsonObject item = value.toObject();
                const QString trackName = item.value("trackName").toString().trimmed();
                const QString artistName = item.value("artistName").toString().trimmed();
                const QString trackUrl = item.value("trackViewUrl").toString().trimmed();
                QString trackId = QString::number(item.value("trackId").toVariant().toLongLong());
                if(trackId == "0") trackId = trackName + "|" + artistName;
                if(trackName.isEmpty() || artistName.isEmpty() || trackUrl.isEmpty())
                    continue;

                double delta = 1.0 + (keywords.size() - idx) * 0.2;
                if(trackName.toLower().contains(keywords[idx].toLower())) delta += 1.0;
                if(artistName.toLower().contains(keywords[idx].toLower())) delta += 0.8;
                if(candidateMap.contains(trackId))
                {
                    candidateMap[trackId].score += delta;
                }
                else
                {
                    OnlineCandidate c;
                    c.trackId = trackId;
                    c.trackName = trackName;
                    c.artistName = artistName;
                    c.trackUrl = trackUrl;
                    c.score = delta;
                    candidateMap.insert(trackId, c);
                }
            }
        }

        QVector<OnlineCandidate> candidates = candidateMap.values().toVector();
        std::sort(candidates.begin(), candidates.end(), [](const OnlineCandidate& a, const OnlineCandidate& b){ return a.score > b.score; });
        QJsonArray data;
        QSet<QString> used;
        for(int i = 0; i < candidates.size() && data.size() < 4; ++i)
        {
            const QString text = QString("%1 - %2").arg(candidates[i].trackName, candidates[i].artistName).trimmed();
            const QString key = text.toLower();
            if(used.contains(key)) continue;
            QJsonObject rec;
            rec.insert("path", images[data.size() % images.size()].toObject().value("path").toString());
            rec.insert("text", text);
            rec.insert("query", candidates[i].trackName);
            rec.insert("musicId", "");
            rec.insert("url", candidates[i].trackUrl);
            data.append(rec);
            used.insert(key);
        }
        return data;
    };
    recommendWatcher->setFuture(QtConcurrent::run(task));
}

QJsonArray QQMusic::fetchOnlineRecommendData(int takeCount)
{
    if(!onlineRecommendCache.isEmpty()
            && onlineRecommendCacheTime.isValid()
            && onlineRecommendCacheTime.secsTo(QDateTime::currentDateTime()) < 300)
    {
        return onlineRecommendCache;
    }

    QStringList keywordCandidates;
    keywordCandidates << "热门 华语" << "流行 热歌" << "抖音 热门";

    QSqlQuery searchQuery;
    searchQuery.prepare("SELECT extraInfo FROM UserBehavior WHERE behaviorType='SEARCH' AND extraInfo IS NOT NULL AND extraInfo!='' ORDER BY createdAt DESC LIMIT 6");
    if(searchQuery.exec())
    {
        while(searchQuery.next())
        {
            const QString kw = searchQuery.value(0).toString().trimmed();
            if(!kw.isEmpty())
            {
                keywordCandidates << kw;
            }
        }
    }

    for(auto it = musicList.begin(); it != musicList.end(); ++it)
    {
        if(it->getIsLike() || it->getIsHistory())
        {
            keywordCandidates << it->getMusicName();
            keywordCandidates << it->getMusicSinger();
        }
    }

    QStringList uniqueKeywords;
    for(const auto& kw : keywordCandidates)
    {
        const QString normalized = kw.trimmed();
        if(normalized.size() < 2)
        {
            continue;
        }
        if(!uniqueKeywords.contains(normalized, Qt::CaseInsensitive))
        {
            uniqueKeywords << normalized;
        }
        if(uniqueKeywords.size() >= 8)
        {
            break;
        }
    }

    struct OnlineCandidate
    {
        QString trackId;
        QString trackName;
        QString artistName;
        QString trackUrl;
        double score = 0.0;
    };

    QMap<QString, OnlineCandidate> candidateMap;
    for(int idx = 0; idx < uniqueKeywords.size(); ++idx)
    {
        const QString& keyword = uniqueKeywords[idx];
        QByteArray body;
        QString errorMessage;
        if(!requestItunesSongsJson(keyword, qMax(takeCount * 2, 10), body, &errorMessage))
        {
            qDebug() << "在线推荐拉取失败:" << keyword << errorMessage;
            continue;
        }

        QJsonParseError err;
        QJsonDocument doc = QJsonDocument::fromJson(body, &err);
        if(err.error != QJsonParseError::NoError || !doc.isObject())
        {
            continue;
        }

        const QJsonArray results = doc.object().value("results").toArray();
        for(const auto& value : results)
        {
            const QJsonObject item = value.toObject();
            const QString trackName = item.value("trackName").toString().trimmed();
            const QString artistName = item.value("artistName").toString().trimmed();
            const QString trackUrl = item.value("trackViewUrl").toString().trimmed();
            QString trackId = QString::number(item.value("trackId").toVariant().toLongLong());
            if(trackId == "0")
            {
                trackId = trackName + "|" + artistName;
            }
            if(trackName.isEmpty() || artistName.isEmpty())
            {
                continue;
            }

            double delta = 1.0 + (uniqueKeywords.size() - idx) * 0.2;
            const QString lowName = trackName.toLower();
            const QString lowArtist = artistName.toLower();
            const QString lowKeyword = keyword.toLower();
            if(lowName.contains(lowKeyword))
                delta += 1.0;
            if(lowArtist.contains(lowKeyword))
                delta += 0.8;

            if(candidateMap.contains(trackId))
            {
                candidateMap[trackId].score += delta;
            }
            else
            {
                OnlineCandidate c;
                c.trackId = trackId;
                c.trackName = trackName;
                c.artistName = artistName;
                c.trackUrl = trackUrl;
                c.score = delta;
                candidateMap.insert(trackId, c);
            }
        }
    }

    QVector<OnlineCandidate> candidates = candidateMap.values().toVector();
    std::sort(candidates.begin(), candidates.end(), [](const OnlineCandidate& a, const OnlineCandidate& b){
        return a.score > b.score;
    });

    QJsonArray images = randomPiction();
    QJsonArray data;
    QSet<QString> usedDisplayTexts;
    QSet<QString> usedTrackNames;
    for(int i = 0; i < candidates.size() && data.size() < takeCount; ++i)
    {
        if(candidates[i].trackUrl.isEmpty())
        {
            continue;
        }
        const QString displayText = QString("%1 - %2").arg(candidates[i].trackName, candidates[i].artistName).trimmed();
        const QString trackKey = candidates[i].trackName.trimmed().toLower();
        if(displayText.isEmpty() || trackKey.isEmpty() || usedDisplayTexts.contains(displayText.toLower()) || usedTrackNames.contains(trackKey))
        {
            continue;
        }
        QJsonObject rec;
        rec.insert("path", images[data.size() % images.size()].toObject().value("path").toString());
        rec.insert("text", displayText);
        rec.insert("query", candidates[i].trackName);
        rec.insert("musicId", "");
        rec.insert("url", candidates[i].trackUrl);
        data.append(rec);
        usedDisplayTexts.insert(displayText.toLower());
        usedTrackNames.insert(trackKey);
    }

    if(!data.isEmpty())
    {
        onlineRecommendCache = data;
        onlineRecommendCacheTime = QDateTime::currentDateTime();
    }
    return data;
}

bool QQMusic::requestItunesSongsJson(const QString& keyword, int limit, QByteArray& responseBody, QString* errorMessage)
{
    QUrl url("https://itunes.apple.com/search");
    QUrlQuery query;
    query.addQueryItem("term", keyword);
    query.addQueryItem("media", "music");
    query.addQueryItem("entity", "song");
    query.addQueryItem("limit", QString::number(limit));
    url.setQuery(query);

    QString curlExe = QStandardPaths::findExecutable("curl.exe");
    if(curlExe.isEmpty())
    {
        curlExe = "C:/Windows/System32/curl.exe";
    }

    QProcess curlProc(this);
    curlProc.start(curlExe, QStringList() << "--silent" << "--show-error" << "--fail" << "--location" << url.toString(QUrl::FullyEncoded));
    if(curlProc.waitForFinished(20000) && curlProc.exitStatus() == QProcess::NormalExit && curlProc.exitCode() == 0)
    {
        responseBody = curlProc.readAllStandardOutput();
        return !responseBody.isEmpty();
    }

    QString ps = "try { "
                 "$ProgressPreference='SilentlyContinue'; "
                 "$r = Invoke-WebRequest -Uri '" + url.toString(QUrl::FullyEncoded) + "' -UseBasicParsing -TimeoutSec 20; "
                 "[Console]::OutputEncoding=[System.Text.Encoding]::UTF8; "
                 "$r.Content "
                 "} catch { "
                 "Write-Error $_.Exception.Message; exit 1 "
                 "}";
    QProcess psProc(this);
    psProc.start("powershell.exe", QStringList() << "-NoProfile" << "-ExecutionPolicy" << "Bypass" << "-Command" << ps);
    if(psProc.waitForFinished(25000) && psProc.exitStatus() == QProcess::NormalExit && psProc.exitCode() == 0)
    {
        responseBody = psProc.readAllStandardOutput();
        return !responseBody.isEmpty();
    }

    if(errorMessage)
    {
        QString curlErr = QString::fromUtf8(curlProc.readAllStandardError()).trimmed();
        QString psErr = QString::fromUtf8(psProc.readAllStandardError()).trimmed();
        *errorMessage = QString("curl=%1 | powershell=%2")
                            .arg(curlErr.isEmpty() ? "unknown" : curlErr,
                                 psErr.isEmpty() ? "unknown" : psErr);
    }
    return false;
}

QJsonArray QQMusic::generateCategoryData() const
{
    struct CategoryItem
    {
        const char* text;
        const char* image;
        const char* url;
    };

    const CategoryItem items[] = {
        {"华语流行", ":/images/rec/001.png", "https://y.qq.com/n/ryqq/playlist/9209322007"},
        {"经典老歌", ":/images/rec/003.png", "https://y.qq.com/n/ryqq/playlist/7490977317"},
        {"摇滚热单", ":/images/rec/004.png", "https://y.qq.com/n/ryqq/playlist/2442457374"},
        {"治愈民谣", ":/images/rec/005.png", "https://y.qq.com/n/ryqq/playlist/2244708022"},
        {"轻音乐", ":/images/rec/006.png", "https://y.qq.com/n/ryqq/playlist/2292794358"},
        {"夜晚助眠", ":/images/rec/007.png", "https://y.qq.com/n/ryqq/playlist/2193275895"},
        {"运动燃脂", ":/images/rec/008.png", "https://y.qq.com/n/ryqq/playlist/7250583522"},
        {"ACG精选", ":/images/rec/009.png", "https://y.qq.com/n/ryqq/playlist/2571465092"}
    };

    QJsonArray arr;
    for(const auto& item : items)
    {
        QJsonObject obj;
        obj.insert("text", item.text);
        obj.insert("path", item.image);
        obj.insert("query", item.text);
        obj.insert("musicId", "");
        obj.insert("url", item.url);
        arr.append(obj);
    }
    return arr;
}

void QQMusic::refreshRecommendModule()
{
    ui->recMusicBox->setRecData(generateRecommendData(4)); // instant fallback
    if(!onlineRecommendCache.isEmpty())
    {
        ui->recMusicBox->setRecData(onlineRecommendCache);
    }
    ui->supplyMuscBox->setRecData(generateCategoryData());
}

void QQMusic::onRefreshRecommendClicked()
{
    onlineRecommendCache = QJsonArray();
    onlineRecommendCacheTime = QDateTime();
    startOnlineRecommendRefresh(true);
}

void QQMusic::onOnlineRecommendReady()
{
    recommendLoading = false;
    refreshRecommendBtn->setText("换一批推荐");
    refreshRecommendBtn->setEnabled(true);

    const QJsonArray data = recommendWatcher->result();
    if(data.isEmpty())
    {
        return;
    }
    onlineRecommendCache = data;
    onlineRecommendCacheTime = QDateTime::currentDateTime();
    ui->recMusicBox->setRecData(onlineRecommendCache);
}

void QQMusic::recordUserBehavior(const QString &musicId, const QString &behaviorType, double weight, const QString &extraInfo)
{
    QSqlQuery query;
    query.prepare("INSERT INTO UserBehavior(musicId, behaviorType, weight, extraInfo, createdAt) VALUES(?,?,?,?,?)");
    query.addBindValue(musicId);
    query.addBindValue(behaviorType);
    query.addBindValue(weight);
    query.addBindValue(extraInfo);
    query.addBindValue(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));
    if(!query.exec())
    {
        qDebug()<<"行为写入失败:"<<query.lastError().text();
    }
}

void QQMusic::openThirdPartyMusicPage(const QString &keyword)
{
    if(keyword.trimmed().isEmpty())
    {
        return;
    }

    QUrl url("https://y.qq.com/n/ryqq/search");
    QUrlQuery query;
    query.addQueryItem("w", keyword.trimmed());
    query.addQueryItem("t", "0");
    url.setQuery(query);
    QDesktopServices::openUrl(url);
}

void QQMusic::applySkinTheme()
{
    QString qss;
    if(currentSkinTheme == 1)
    {
        qss = "#bodyLeft,#head,#controlBox,#progressBar{background-color:#1f1f1f;}"
              "#bodyRight{background-image:url(:/images/recentbg.png);background-position:center;background-repeat:no-repeat;}"
              "#bodyLeft QLabel,#head QLabel,#bodyRight QLabel,#controlBox QLabel{color:#EAEAEA;}"
              "#recText,#recMusicText,#supplyMusicText{color:#F0F0F0;}";
    }
    else if(currentSkinTheme == 2)
    {
        qss = "#bodyLeft{background-color:#EAF3FF;}"
              "#head{background-color:#DCEBFF;}"
              "#bodyRight{background-image:url(:/images/ilikebg.png);background-position:center;background-repeat:no-repeat;}"
              "#controlBox,#progressBar{background-color:#F4F9FF;}"
              "#bodyLeft QLabel,#head QLabel,#bodyRight QLabel,#controlBox QLabel{color:#1E3A5F;}"
              "#recText,#recMusicText,#supplyMusicText{color:#1E3A5F;}";
    }
    else
    {
        qss = "#bodyLeft{background-color:#F0F0F0;}"
              "#head,#controlBox,#progressBar{background-color:#F8F8F8;}"
              "#bodyRight{background-image:url(:/images/bg.png);background-position:center;background-repeat:no-repeat;}"
              "#bodyLeft QLabel,#head QLabel,#bodyRight QLabel,#controlBox QLabel{color:#222222;}"
              "#recText,#recMusicText,#supplyMusicText{color:#1F1F1F;}";
    }

    this->setStyleSheet(qss);
}

void QQMusic::applySidebarLayoutStyle()
{
    if(ui->leftBox)
    {
        ui->leftBox->setMinimumHeight(0);
        ui->leftBox->setMaximumHeight(QWIDGETSIZE_MAX);
    }
    if(ui->verticalLayout_4)
    {
        ui->verticalLayout_4->setContentsMargins(6, 8, 6, 0);
        ui->verticalLayout_4->setSpacing(12);
    }
    if(ui->verticalLayout_5)
    {
        ui->verticalLayout_5->setContentsMargins(6, 10, 6, 0);
        ui->verticalLayout_5->setSpacing(10);
    }
    if(ui->verticalLayout_6)
    {
        ui->verticalLayout_6->setContentsMargins(6, 6, 6, 0);
        ui->verticalLayout_6->setSpacing(10);
    }
    if(ui->myMusicText)
    {
        // 我的音乐标题：次一级字号
        ui->myMusicText->setStyleSheet("font-size:20px;font-weight:600;color:#333333;padding-left:8px;");
    }

    const QList<BtForm*> menuButtons = ui->bodyLeft->findChildren<BtForm*>();
    for(BtForm* btn : menuButtons)
    {
        if(!btn) continue;
        // 默认其它按钮：同高、同间距
        btn->setMinimumHeight(36);
        btn->setMaximumHeight(36);

        QLabel* textLabel = btn->findChild<QLabel*>("btText");
        if(textLabel)
        {
            textLabel->setStyleSheet("font-size:16px;color:#222222;");
        }
    }

    // 推荐按钮：最上面且最大
    if(ui->rec)
    {
        ui->rec->setMinimumHeight(52);
        ui->rec->setMaximumHeight(52);
        QLabel* recText = ui->rec->findChild<QLabel*>("btText");
        if(recText)
        {
            recText->setStyleSheet("font-size:24px;font-weight:700;color:#222222;");
        }
    }

    // 换肤按钮：放到最底部后，尺寸与普通按钮一致
    if(skinBt)
    {
        skinBt->setMinimumHeight(36);
        skinBt->setMaximumHeight(36);
    }

    // 硬性保证“换肤”在左侧布局最底部：推荐/我的音乐在上，弹簧在中，换肤在底
    if(ui->verticalLayout_3 && skinBt)
    {
        ui->verticalLayout_3->removeWidget(skinBt);
        ui->verticalLayout_3->addWidget(skinBt, 0, Qt::AlignBottom);
    }
}

void QQMusic::connectSignalAndSlots()
{
    // 关联BtForm的信号和处理该信号的槽函数
    connect(ui->rec, &BtForm::btClick, this, &QQMusic::onBtFormClick);

    connect(ui->like, &BtForm::btClick, this, &QQMusic::onBtFormClick);
    connect(ui->local, &BtForm::btClick, this, &QQMusic::onBtFormClick);
    connect(ui->recent, &BtForm::btClick, this, &QQMusic::onBtFormClick);
    connect(onlineSearchBt, &BtForm::btClick, this, &QQMusic::onBtFormClick);
    connect(mvBt, &BtForm::btClick, this, &QQMusic::onBtFormClick);
    connect(skinBt, &BtForm::btClick, this, &QQMusic::onBtFormClick);
    connect(deleteItemBtn, &QPushButton::clicked, this, &QQMusic::onDeleteCurrentItemClicked);

    // 收藏或者不收藏处理
    connect(ui->likePage, &CommonPage::updataLikeMusic, this, &QQMusic::updateLikeMusicAndPage);
    connect(ui->localPage, &CommonPage::updataLikeMusic, this, &QQMusic::updateLikeMusicAndPage);
    connect(ui->recentPage, &CommonPage::updataLikeMusic, this, &QQMusic::updateLikeMusicAndPage);


    // 播放控制区的信号和槽函数关联
    connect(ui->play, &QPushButton::clicked, this, &QQMusic::onPlayMusic);
    connect(ui->playUp, &QPushButton::clicked, this, &QQMusic::onPlayUpClicked);
    connect(ui->playDown, &QPushButton::clicked, this, &QQMusic::onPlayDownClicked);
    connect(ui->playMode, &QPushButton::clicked, this, &QQMusic::onPlaybackModeClicked);

    // likePage、localPage、recentPage都有播放所有按钮
    connect(ui->likePage, &CommonPage::playAll, this, &QQMusic::onPlayAll);
    connect(ui->localPage, &CommonPage::playAll, this, &QQMusic::onPlayAll);
    connect(ui->recentPage, &CommonPage::playAll, this, &QQMusic::onPlayAll);

    // 处理likePage、localPage、recentPage中ListItemBox双击
    connect(ui->likePage, &CommonPage::playMusicByIndex, this, &QQMusic::playMusicByIndex);
    connect(ui->localPage, &CommonPage::playMusicByIndex, this, &QQMusic::playMusicByIndex);
    connect(ui->recentPage, &CommonPage::playMusicByIndex, this, &QQMusic::playMusicByIndex);

    // 歌词按钮点击信号和槽函数
    connect(ui->lrcWord, &QPushButton::clicked, this, &QQMusic::onLrcWordClicked);

    // 处理静音
    connect(volumeTool, &VolumeTool::setMusicMuted, this, &QQMusic::setPlayerMuted);

    // 处理音量大小
    connect(volumeTool, &VolumeTool::setMusicVolume, this, &QQMusic::setPlayerVolume);

    // MusicSlider::setMusicSliderPosiont
    connect(ui->progressBar, &MusicSlider::setMusicSliderPositon, this, &QQMusic::onMusicSliderChanged);

    connect(ui->lineEdit, &QLineEdit::textChanged, this, [=](const QString& text){
        searchKeyword = text;
        applySearchFilter();
        if(text.trimmed().size() >= 2)
        {
            recordUserBehavior("", "SEARCH", 0.4, text.trimmed());
        }
    });

    connect(ui->recMusicBox, &RecBox::recItemClicked, this, &QQMusic::onRecItemClicked);
    connect(ui->supplyMuscBox, &RecBox::recItemClicked, this, &QQMusic::onRecItemClicked);
    connect(refreshRecommendBtn, &QPushButton::clicked, this, &QQMusic::onRefreshRecommendClicked);
    connect(recommendWatcher, &QFutureWatcher<QJsonArray>::finished, this, &QQMusic::onOnlineRecommendReady);

    connect(onlineSearchBtn, &QPushButton::clicked, this, &QQMusic::executeOnlineSearch);
    connect(onlineSearchEdit, &QLineEdit::returnPressed, this, &QQMusic::executeOnlineSearch);
    connect(onlineSearchManager, &QNetworkAccessManager::finished, this, &QQMusic::onOnlineSearchFinished);
    connect(onlineResultList, &QListWidget::doubleClicked, this, [=](const QModelIndex& index){
        if(index.row() < 0 || index.row() >= onlineResultItems.size())
        {
            return;
        }
        const QUrl targetUrl = onlineResultItems[index.row()].targetUrl;
        if(targetUrl.isValid() && !targetUrl.isEmpty())
        {
            QDesktopServices::openUrl(targetUrl);
        }
    });
    connect(mvListWidget, &QListWidget::doubleClicked, this, [=](const QModelIndex& index){
        if(!index.isValid() || index.row() < 0 || index.row() >= mvUrls.size())
            return;
        playMvAtIndex(index.row());
    });

}

void QQMusic::applySearchFilter()
{
    ui->likePage->reFresh(musicList, searchKeyword);
    ui->localPage->reFresh(musicList, searchKeyword);
    ui->recentPage->reFresh(musicList, searchKeyword);
}

void QQMusic::executeOnlineSearch()
{
    const QString keyword = onlineSearchEdit->text().trimmed();
    if(keyword.isEmpty())
    {
        onlineStatusLabel->setText("请输入搜索关键词。");
        return;
    }

    onlineStatusLabel->setText("正在搜索...");
    onlineResultList->clear();
    onlineResultItems.clear();

    const bool sslReady = QSslSocket::supportsSsl();
    if(!sslReady)
    {
        QString err1;
        if(!executeOnlineSearchByCurl(keyword, &err1))
        {
            QString err2;
            if(!executeOnlineSearchByPowerShell(keyword, &err2))
            {
                onlineStatusLabel->setText(QString("搜索失败：TLS 不可用。curl: %1；PowerShell: %2").arg(err1, err2));
            }
        }
        return;
    }

    QUrl url(sslReady ? "https://itunes.apple.com/search" : "http://itunes.apple.com/search");
    QUrlQuery query;
    query.addQueryItem("term", keyword);
    query.addQueryItem("media", "music");
    query.addQueryItem("entity", "song");
    query.addQueryItem("limit", "30");
    url.setQuery(query);

    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::UserAgentHeader, "QQMusic-Qt-Client");
    onlineSearchManager->get(request);
}

void QQMusic::onOnlineSearchFinished(QNetworkReply *reply)
{
    const QByteArray body = reply->readAll();
    if(reply->error() != QNetworkReply::NoError)
    {
        onlineStatusLabel->setText(QString("搜索失败：%1").arg(reply->errorString()));
        reply->deleteLater();
        return;
    }

    applyOnlineSearchResultJson(body);
    reply->deleteLater();
}


bool QQMusic::executeOnlineSearchByCurl(const QString& keyword, QString* errorMessage)
{
    QUrl url("https://itunes.apple.com/search");
    QUrlQuery query;
    query.addQueryItem("term", keyword);
    query.addQueryItem("media", "music");
    query.addQueryItem("entity", "song");
    query.addQueryItem("limit", "30");
    url.setQuery(query);

    QString curlExe = QStandardPaths::findExecutable("curl.exe");
    if(curlExe.isEmpty())
    {
        curlExe = "C:/Windows/System32/curl.exe";
    }
    QProcess proc(this);
    proc.start(curlExe, QStringList() << "--silent" << "--show-error" << "--fail" << "--location" << url.toString(QUrl::FullyEncoded));
    if(!proc.waitForFinished(20000) || proc.exitStatus() != QProcess::NormalExit || proc.exitCode() != 0)
    {
        if(errorMessage)
        {
            QString err = proc.readAllStandardError().trimmed();
            if(err.isEmpty())
                err = "curl 执行失败";
            *errorMessage = err;
        }
        return false;
    }

    applyOnlineSearchResultJson(proc.readAllStandardOutput());
    if(!onlineResultItems.isEmpty())
    {
        onlineStatusLabel->setText(QString("当前未启用 TLS，已通过 curl 获取结果：%1 首。").arg(onlineResultItems.size()));
    }
    return true;
}

bool QQMusic::executeOnlineSearchByPowerShell(const QString& keyword, QString* errorMessage)
{
    QUrl url("https://itunes.apple.com/search");
    QUrlQuery query;
    query.addQueryItem("term", keyword);
    query.addQueryItem("media", "music");
    query.addQueryItem("entity", "song");
    query.addQueryItem("limit", "30");
    url.setQuery(query);

    QString ps = "try { "
                 "$ProgressPreference='SilentlyContinue'; "
                 "$r = Invoke-WebRequest -Uri '" + url.toString(QUrl::FullyEncoded) + "' -UseBasicParsing -TimeoutSec 20; "
                 "[Console]::OutputEncoding=[System.Text.Encoding]::UTF8; "
                 "$r.Content "
                 "} catch { "
                 "Write-Error $_.Exception.Message; exit 1 "
                 "}";
    QProcess proc(this);
    proc.start("powershell.exe", QStringList() << "-NoProfile" << "-ExecutionPolicy" << "Bypass" << "-Command" << ps);
    if(!proc.waitForFinished(25000) || proc.exitStatus() != QProcess::NormalExit || proc.exitCode() != 0)
    {
        if(errorMessage)
        {
            QString err = proc.readAllStandardError().trimmed();
            if(err.isEmpty())
                err = "PowerShell 请求失败";
            *errorMessage = err;
        }
        return false;
    }

    applyOnlineSearchResultJson(proc.readAllStandardOutput());
    if(!onlineResultItems.isEmpty())
    {
        onlineStatusLabel->setText(QString("当前未启用 TLS，已通过 PowerShell 获取结果：%1 首。").arg(onlineResultItems.size()));
    }
    return true;
}

void QQMusic::applyOnlineSearchResultJson(const QByteArray& body)
{
    QJsonParseError err;
    QJsonDocument doc = QJsonDocument::fromJson(body, &err);
    if(err.error != QJsonParseError::NoError || !doc.isObject())
    {
        onlineStatusLabel->setText("搜索结果解析失败。");
        return;
    }

    QJsonArray results = doc.object().value("results").toArray();
    for(const auto& value : results)
    {
        QJsonObject obj = value.toObject();
        QString targetUrl = obj.value("trackViewUrl").toString().trimmed();
        if(targetUrl.isEmpty())
        {
            targetUrl = obj.value("collectionViewUrl").toString().trimmed();
        }
        if(targetUrl.isEmpty())
            continue;

        OnlineMusicItem item;
        item.title = obj.value("trackName").toString("未知歌曲");
        item.artist = obj.value("artistName").toString("未知歌手");
        item.album = obj.value("collectionName").toString("未知专辑");
        item.targetUrl = QUrl(targetUrl);
        onlineResultItems.push_back(item);

        QListWidgetItem* row = new QListWidgetItem(
                    QString("%1 - %2    [%3]").arg(item.artist, item.title, item.album),
                    onlineResultList);
        row->setToolTip(item.targetUrl.toString());
    }

    if(onlineResultItems.isEmpty())
    {
        onlineStatusLabel->setText("未搜索到可跳转的结果，请更换关键词。");
    }
    else
    {
        onlineStatusLabel->setText(QString("共找到 %1 首，双击即可跳转。").arg(onlineResultItems.size()));
    }
}


void QQMusic::updateBtformAnimal()
{
    // 获取currentPage在stackedWidget中的索引
    int index = ui->stackedWidget->indexOf(currentPage);
    if(-1 == index)
    {
        qDebug()<<"该页面不存在";
        return;
    }

    // 获取QQMusci界面上所有的btForm
    QList<BtForm*> btForms = this->findChildren<BtForm*>();
    for(auto btForm : btForms)
    {
        if(btForm->getPageId() == index)
        {
            // 将currentPage对鱼竿的btForm找到了
            btForm->showAnimal(true);
        }
        else
        {
            btForm->showAnimal(false);
        }
    }
}

void QQMusic::onQQMusicQuit()
{
    // 歌曲信息写入数据库
    musicList.writeToDB();

    // 断开与SQLite的链接
    sqlite.close();

    // 关闭窗口
    close();
}

void QQMusic::mouseMoveEvent(QMouseEvent *event)
{
    if(event->buttons() == Qt::LeftButton && isDrag)
    {
        move(event->globalPos() - dragPos);

        qDebug()<<"mouse move";
        return;
    }

    QWidget::mouseMoveEvent(event);
}

void QQMusic::mousePressEvent(QMouseEvent *event)
{
    if(event->button() == Qt::LeftButton)
    {
        isDrag = true;
        // 获取鼠标相对于电脑屏幕左上角的全局坐标
        dragPos = event->globalPos() - geometry().topLeft();
        return;
    }

     QWidget::mousePressEvent(event);
}

void QQMusic::on_quit_clicked()
{
    hide();
}

void QQMusic::onBtFormClick(int pageId)
{
    // 清除之前btForm按钮的颜色背景
    // 获取所有的BtForm按钮
    QList<BtForm*> btFormList = this->findChildren<BtForm*>();
    for(auto btForm : btFormList)
    {
        if(btForm->getPageId() != pageId)
        {
            btForm->clearBackground();
        }
    }

    ui->stackedWidget->setCurrentIndex(pageId);
    if(pageId == 7)
    {
        isMvMode = true;
        currentPage = nullptr;
        // MV页面只允许mvPlayer绑定视频输出，避免与主player争抢同一渲染窗口导致白屏或报错
        player->setVideoOutput(static_cast<QVideoWidget*>(nullptr));
        mvPlayer->setVideoOutput(mvVideoWidget);
        ui->lineEdit->setPlaceholderText("MV模式：使用下方“+”按钮添加本地MV");
        mvVideoWidget->show();
        mvVideoWidget->raise();
        mvHintLabel->setText("先添加MV，再用底部播放控件操作。");
    }
    else
    {
        if(isMvMode)
        {
            mvPlayer->setVideoOutput(static_cast<QVideoWidget*>(nullptr));
        }
        isMvMode = false;
        if(pageId == 3)
        {
            currentPage = ui->likePage;
        }
        else if(pageId == 4)
        {
            currentPage = ui->localPage;
        }
        else if(pageId == 5)
        {
            currentPage = ui->recentPage;
        }
        ui->lineEdit->setPlaceholderText("搜索歌曲/歌手/专辑");
    }
    applySearchFilter();
    qDebug()<<"切换页面"<<pageId;

    isDrag = false;
}

void QQMusic::updateLikeMusicAndPage(bool isLike, const QString &musicId)
{
    // 1. 修改状态
    auto it = musicList.findMusicByMusicId(musicId);
    if(it != musicList.end())
    {
        it->setIsLike(isLike);
    }

    // 2. 更新Page页面的歌曲列表
    applySearchFilter();
    recordUserBehavior(musicId, isLike ? "LIKE" : "UNLIKE", isLike ? 3.0 : -1.0);
    refreshRecommendModule();
}

void QQMusic::on_volume_clicked()
{
    // 1. 获取ui->volume控件的left-top坐标，并转换为基于屏幕的全局坐标
    QPoint point = ui->volume->mapToGlobal(QPoint(0, 0));

    // 2. 计算volumeTool需要移动到的位置：即ui->volume的正上方偏左一半
    QPoint volumeLeftTop = point - QPoint(volumeTool->width()/2, volumeTool->height());

    volumeLeftTop.setX(volumeLeftTop.x()+15);
    volumeLeftTop.setY(volumeLeftTop.y()+30);

    // 3. 移动volumeTool
    volumeTool->move(volumeLeftTop);

    // 4. 窗口显示
    volumeTool->show();
}

void QQMusic::on_addLocal_clicked()
{
    if(isMvMode)
    {
        const QStringList files = QFileDialog::getOpenFileNames(
                    this,
                    "添加本地MV",
                    QDir::homePath(),
                    "Video Files (*.mp4 *.mkv *.avi *.mov *.wmv *.flv)");
        if(files.isEmpty())
        {
            return;
        }
        mvPlayer->stop();
        mvUrls.clear();
        mvPlayList->clear();
        mvListWidget->clear();
        for(const QString& file : files)
        {
            const QUrl url = QUrl::fromLocalFile(file);
            if(!url.isValid())
            {
                continue;
            }
            if(!mvUrls.contains(url))
            {
                mvUrls.push_back(url);
                mvPlayList->addMedia(url);
                mvListWidget->addItem(QFileInfo(file).fileName());
                persistMvPathToDB(file);
            }
        }
        if(!mvUrls.isEmpty())
        {
            currentMvIndex = 0;
            mvListWidget->setCurrentRow(0);
            ui->musicName->setText(QFileInfo(mvUrls[0].toLocalFile()).fileName());
            ui->musicSinger->setText("本地MV");
            mvHintLabel->setText(QString("已加载 %1 个MV，点击底部播放按钮开始播放。").arg(mvUrls.size()));
        }
        else
        {
            mvHintLabel->setText("未加载到可播放的MV文件。");
        }
        return;
    }

    QFileDialog fileDialog(this);

    // 设置窗口的标题
    fileDialog.setWindowTitle("添加本地下载音乐");

    // 设置文件对话框默认的打开路径
    QDir dir(QDir::currentPath());
    dir.cdUp();
    QString projectPaht = dir.path();
    projectPaht += "/QQMusic/musics/";
    qDebug()<<projectPaht;
    fileDialog.setDirectory(projectPaht);


    // 设置一次多开多个
    fileDialog.setFileMode(QFileDialog::ExistingFiles);

    // 通过文件后缀
    // fileDialog.setNameFilter("代码文件(*.h *.c *.hpp *.cpp)");
    // fileDialog.setNameFilter("图片文件(*.png *.bmp *.jpg)");

    // 通过文件的MIME类型来过滤
    QStringList mimeTypeFilters;
     mimeTypeFilters << "application/octet-stream";    // All(*)
     fileDialog.setMimeTypeFilters(mimeTypeFilters);

    if(QDialog::Accepted == fileDialog.exec())
    {
        // 获取选中的文件
        QList<QUrl> fileUrls = fileDialog.selectedUrls();

        // fileUrls: 内部存放的是刚刚选中的文件的url路径
        // 需要将文件信息填充到本地下载

        // 将所有音乐添加到音乐列表中，MusicList
        // musicList中管理的是解析之后的Music对象
        musicList.addMusicsByUrl(fileUrls);

        // 将歌曲信息更新到CommonPage页面的的listWidget中
        // 将CommonPage切换到本地下载的页面
        ui->stackedWidget->setCurrentIndex(4);

        ui->localPage->reFresh(musicList, searchKeyword);

        // 将localPage中的歌曲添加到媒体播放列表中
        ui->localPage->addMusicToPlaylist(musicList, playList);
        refreshRecommendModule();
    }
}

void QQMusic::loadMvListFromDB()
{
    mvUrls.clear();
    if(mvPlayList) mvPlayList->clear();
    if(mvListWidget)
    {
        mvListWidget->clear();
    }

    QSqlQuery query;
    if(!query.exec("SELECT mvPath FROM MvInfo ORDER BY id ASC"))
    {
        qDebug()<<"读取MV列表失败:"<<query.lastError().text();
        return;
    }

    while(query.next())
    {
        const QString path = query.value(0).toString();
        if(path.trimmed().isEmpty() || !QFileInfo::exists(path))
        {
            continue;
        }
        const QUrl url = QUrl::fromLocalFile(path);
        if(!url.isValid() || mvUrls.contains(url))
        {
            continue;
        }
        mvUrls.push_back(url);
    }

    for(const QUrl& url : mvUrls)
    {
        if(mvListWidget)
        {
            mvListWidget->addItem(QFileInfo(url.toLocalFile()).fileName());
        }
    }
}

void QQMusic::persistMvPathToDB(const QString& localPath)
{
    if(localPath.trimmed().isEmpty())
    {
        return;
    }
    QSqlQuery query;
    query.prepare("INSERT OR IGNORE INTO MvInfo(mvPath, createdAt) VALUES(?, ?)");
    query.addBindValue(localPath);
    query.addBindValue(QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss"));
    if(!query.exec())
    {
        qDebug()<<"写入MV路径失败:"<<query.lastError().text();
    }
}

void QQMusic::onLrcWordClicked()
{
    lrcPage->show();
    lrcPageAnimal->start();
}


///////////////////////////////////////////////////////////////////////
// 播放控制说明

// 播放和暂停
void QQMusic::onPlayMusic()
{
    if(isMvMode)
    {
        if(mvUrls.isEmpty())
        {
            mvHintLabel->setText("请先添加本地MV。");
            return;
        }
        if(currentMvIndex < 0 || currentMvIndex >= mvUrls.size())
        {
            currentMvIndex = qMax(0, currentMvIndex);
            playMvAtIndex(currentMvIndex);
            return;
        }
        if(QMediaPlayer::PlayingState == mvPlayer->state())
            mvPlayer->pause();
        else if(QMediaPlayer::PausedState == mvPlayer->state())
            mvPlayer->play();
        else
            playMvAtIndex(currentMvIndex);
        return;
    }

    if(QMediaPlayer::PlayingState == player->state())
    {
        // 播放中点击，应该暂停
        player->pause();
        //ui->play->setIcon(QIcon(":/images/play3.png"));
    }
    else if(QMediaPlayer::PausedState == player->state())
    {
        // 暂停状态中点击按钮，应该继续播放
        player->play();
        //ui->play->setIcon(QIcon(":/images/play_on.png"));
    }
    else if(QMediaPlayer::StoppedState == player->state())
    {
        if(playList->isEmpty())
        {
            CommonPage* pageToBuild = currentPage;
            if(pageToBuild == nullptr)
            {
                pageToBuild = ui->localPage;
            }
            playList->clear();
            pageToBuild->addMusicToPlaylist(musicList, playList, searchKeyword);
            if(playList->isEmpty())
            {
                QMessageBox::information(this, "提示", "当前播放列表为空，请先添加本地音乐或检查搜索过滤条件。");
                return;
            }
            playList->setCurrentIndex(0);
        }
        if(playList->currentIndex() < 0 && playList->mediaCount() > 0)
        {
            playList->setCurrentIndex(0);
        }
        // 刚开始默认为停止状态，当点击播放按钮时，直接播放即可
        player->play();
        //ui->play->setIcon(QIcon(":/images/play_on.png"));
    }
    else
    {
        const QString err = player->errorString().trimmed();
        QMessageBox::warning(this, "播放错误", err.isEmpty() ? "播放器状态异常，未返回详细错误。" : err);
    }
}

void QQMusic::onPlayUpClicked()
{
    if(isMvMode)
    {
        if(mvUrls.isEmpty()) return;
        currentMvIndex--;
        if(currentMvIndex < 0) currentMvIndex = mvUrls.size() - 1;
        playMvAtIndex(currentMvIndex);
        return;
    }
    playList->previous();
}

void QQMusic::onPlayDownClicked()
{
    if(isMvMode)
    {
        if(mvUrls.isEmpty()) return;
        currentMvIndex++;
        if(currentMvIndex >= mvUrls.size()) currentMvIndex = 0;
        playMvAtIndex(currentMvIndex);
        return;
    }
    playList->next();
}

void QQMusic::onPlaybackModeClicked()
{
    // 1. 根据当前播放模式，切换到下一个播放模式
    // 2. 设置ToolTip提示
    // 列表循环--->随机播放--->单曲循环
    // 当状态发生改变的时候，还需要修改按钮上的图标
    if(playList->playbackMode() == QMediaPlaylist::Loop)
    {
        // 随机播放
        playList->setPlaybackMode(QMediaPlaylist::Random);
        ui->playMode->setToolTip("随机播放");
    }
    else if(playList->playbackMode() == QMediaPlaylist::Random)
    {
        // 单曲循环
        playList->setPlaybackMode(QMediaPlaylist::CurrentItemInLoop);
        ui->playMode->setToolTip("单曲循环");
    }
    else if(playList->playbackMode() == QMediaPlaylist::CurrentItemInLoop)
    {
        playList->setPlaybackMode(QMediaPlaylist::Loop);
        ui->playMode->setToolTip("列表循环");
    }
    else
    {
        // 暂不支持
        qDebug()<<"暂不支持";
    }
}

void QQMusic::onPlayAll(PageType pageType)
{
    qDebug()<<"播放所有";
    // 播放page对应的CommonPage页面中的所有歌曲，默认从第0首开始播放
    // 通过pageType找到对应的CommonPage页面
    CommonPage* page = ui->localPage;
    switch(pageType)
    {
    case PageType::LIKE_PAGE:
        page = ui->likePage;
        break;
    case PageType::LOCAL_PAGE:
        page = ui->localPage;
        break;
    case PageType::HISTORY_PAGE:
        page = ui->recentPage;
        break;
    default:
        qDebug()<<"暂不支持的页面";
    }

    // page中记录的就是要播放的页面
    playAllMusicOfCommonPage(page, 0);
}

void QQMusic::playAllMusicOfCommonPage(CommonPage *page, int index)
{
    currentPage = page;
    updateBtformAnimal();

    // 清空之前playlist中的歌曲
    playList->clear();

    // 添加当前要播放的page页面中的所有歌曲
    page->addMusicToPlaylist(musicList, playList, searchKeyword);

    // 播放从第0首开始播放
    playList->setCurrentIndex(index);

    player->play();
}

void QQMusic::playMusicByIndex(CommonPage *page, int index)
{
    playAllMusicOfCommonPage(page, index);
}

void QQMusic::setPlayerMuted(bool isMuted)
{
    if(isMvMode)
    {
        mvPlayer->setMuted(isMuted);
        return;
    }
    player->setMuted(isMuted);
}

void QQMusic::setPlayerVolume(int volume)
{
    if(isMvMode)
    {
        mvPlayer->setVolume(volume);
        return;
    }
    player->setVolume(volume);
}

void QQMusic::onPlayerStateChanged()
{
    if(player->state() == QMediaPlayer::PlayingState)
    {
        ui->play->setIcon(QIcon(":/images/play_on.png"));
    }
    else
    {
        ui->play->setIcon(QIcon(":/images/play3.png"));
    }
}

void QQMusic::onPlaybackModeChanged(QMediaPlaylist::PlaybackMode playbackMode)
{
    if(playbackMode == QMediaPlaylist::Loop)
    {
        ui->playMode->setIcon(QIcon(":/images/list_play.png"));
    }
    else if(playbackMode == QMediaPlaylist::Random)
    {
        ui->playMode->setIcon(QIcon(":/images/shuffle_2.png"));
    }
    else if(playbackMode == QMediaPlaylist::CurrentItemInLoop)
    {
        ui->playMode->setIcon(QIcon(":/images/single_play.png"));
    }
    else
    {
        qDebug()<<"暂不支持该模式";
    }
}

void QQMusic::onCurrentIndexChanged(int index)
{
    if(isMvMode)
    {
        currentMvIndex = index;
        if(index >= 0 && index < mvUrls.size())
        {
            ui->musicName->setText(QFileInfo(mvUrls[index].toLocalFile()).fileName());
            ui->musicSinger->setText("本地MV");
            if(mvListWidget) mvListWidget->setCurrentRow(index);
        }
        return;
    }

    currentIndex = index;
    if(currentPage == nullptr)
    {
        return;
    }
    // 由于CommonPage页面中的歌曲和正在播放的播放列表中的歌曲的先后次序是相同的
    // 知道歌曲在playlist中的索引之后，直接到CommonPage中获取
    // 注意：playlist中的歌曲就是根据CommonPage中的musicOfPage加载
    QString musicId = currentPage->getMusicIdByIndex(index);

    // 本意是想要通过索引拿到歌曲，然后修改歌曲的isHistory属性
    auto it = musicList.findMusicByMusicId(musicId);
    if(it != musicList.end())
    {
        it->setIsHistory(true);
        recordUserBehavior(musicId, "PLAY", 1.0, it->getMusicName());
    }

    ui->recentPage->reFresh(musicList, searchKeyword);
    refreshRecommendModule();
}

void QQMusic::onDurationChanged(qint64 duration)
{
    if(isMvMode)
    {
        totalTime = duration;
        ui->totalTime->setText(QString("%1:%2").arg(duration/1000/60, 2, 10, QChar('0'))
                               .arg(duration/1000%60, 2, 10, QChar('0')));
        return;
    }
    totalTime = duration;
    if(totalTime <= 0)
    {
        ui->totalTime->setText("00:00");
        return;
    }
    // duration为歌曲的总时长,单位为毫秒
    // 需要将整形的总时长转换为min:sec
    // 分：duration/1000/60;
    // 秒：duration/1000%60;
    ui->totalTime->setText(QString("%1:%2").arg(duration/1000/60, 2, 10, QChar('0'))
                           .arg(duration/1000%60, 2, 10, QChar('0')));
}

void QQMusic::onPositionChanged(qint64 position)
{
    if(isMvMode)
    {
        ui->currentTime->setText(QString("%1:%2").arg(position/1000/60, 2, 10, QChar('0'))
                                                 .arg(position/1000%60, 2, 10, QChar('0')));
        if(totalTime > 0) ui->progressBar->setStep(position/(float)totalTime);
        else ui->progressBar->setStep(0);
        return;
    }
    // 更新当前播放时间
    ui->currentTime->setText(QString("%1:%2").arg(position/1000/60, 2, 10, QChar('0'))
                                             .arg(position/1000%60, 2, 10, QChar('0')));

    // 更新进度条的位置
    if(totalTime > 0)
    {
        ui->progressBar->setStep(position/(float)totalTime);
    }
    else
    {
        ui->progressBar->setStep(0);
    }

    // 在歌词界面同步显示歌词
    if(!isMvMode && currentIndex >= 0)
    {
        lrcPage->showLrcWordLine(position);
    }
}

void QQMusic::onMusicSliderChanged(float ration)
{
    if(isMvMode)
    {
        qint64 duration = totalTime*ration;
        ui->currentTime->setText(QString("%1:%2").arg(duration/1000/60, 2, 10, QChar('0'))
                                                 .arg(duration/1000%60, 2, 10, QChar('0')));
        mvPlayer->setPosition(duration);
        return;
    }
    // 根据进度条与总宽度的比率，更新当前播放时间
    qint64 duration = totalTime*ration;
    ui->currentTime->setText(QString("%1:%2").arg(duration/1000/60, 2, 10, QChar('0'))
                                             .arg(duration/1000%60, 2, 10, QChar('0')));

    // 时间修改了之后，播放时间也需要修改
    player->setPosition(duration);
}

void QQMusic::onMetaDataAvailableChanged(bool available)
{
    (int)(available);
    if(isMvMode)
    {
        return;
    }
    if(currentPage == nullptr)
    {
        return;
    }
    // 歌曲名称、歌曲作者直接到Musci对象中获取
    // 此时需要知道媒体源在播放列表中的索引
    QString musicId = currentPage->getMusicIdByIndex(currentIndex);
    auto it = musicList.findMusicByMusicId(musicId);

    QString musicName("未知歌曲");
    QString musicSinger("歌手位置");
    if(it != musicList.end())
    {
        musicName = it->getMusicName();
        musicSinger = it->getMusicSinger();
    }

    ui->musicName->setText(musicName);
    ui->musicSinger->setText(musicSinger);

    // 获取封面图，通过元数据来获取
    QVariant coverimage = player->metaData("ThumbnailImage");
    if(coverimage.isValid())
    {
        QImage image = coverimage.value<QImage>();
        ui->musicCover->setPixmap(QPixmap::fromImage(image));
        currentPage->setMusicImage(QPixmap::fromImage(image));
    }
    else
    {
        qDebug()<<"歌曲没有封面图";
        // 可以设置默认图片
        QString path = ":/images/rec/001.png";
        ui->musicCover->setPixmap(path);
        currentPage->setMusicImage(path);
    }
    ui->musicCover->setScaledContents(true);

    // 解析歌曲的LRC歌词
    if(it != musicList.end())
    {
        // 获取lrc文件的路径
        QString lrcPath = it->getLrcFilePath();

        // 解析lrc文件
        lrcPage->parseLrcFile(lrcPath);
    }
}



void QQMusic::on_skin_clicked()
{
    ui->stackedWidget->setCurrentIndex(8);
}

void QQMusic::onSkinThemeSelected(int themeIndex)
{
    if(themeIndex < 0 || themeIndex > 2)
    {
        return;
    }
    currentSkinTheme = themeIndex;
    applySkinTheme();
    QSettings settings("QQMusic", "QQMusicDesktop");
    settings.setValue("skin/themeIndex", currentSkinTheme);
}

void QQMusic::onDeleteCurrentItemClicked()
{
    if(isMvMode)
    {
        const int row = mvListWidget ? mvListWidget->currentRow() : -1;
        if(row < 0 || row >= mvUrls.size())
        {
            mvHintLabel->setText("请先在MV列表里选中要删除的条目。");
            return;
        }

        const QString localPath = mvUrls[row].toLocalFile();
        mvPlayer->stop();
        mvUrls.remove(row);
        if(mvListWidget)
        {
            delete mvListWidget->takeItem(row);
        }
        if(mvPlayList)
        {
            mvPlayList->removeMedia(row);
        }

        if(!localPath.trimmed().isEmpty())
        {
            QSqlQuery query;
            query.prepare("DELETE FROM MvInfo WHERE mvPath = ?");
            query.addBindValue(localPath);
            if(!query.exec())
            {
                qDebug()<<"删除MV记录失败:"<<query.lastError().text();
            }
        }

        if(mvUrls.isEmpty())
        {
            currentMvIndex = -1;
            mvHintLabel->setText("已删除，MV列表为空。");
            return;
        }

        currentMvIndex = qMin(row, mvUrls.size() - 1);
        if(mvListWidget)
        {
            mvListWidget->setCurrentRow(currentMvIndex);
        }
        mvHintLabel->setText("MV删除成功。");
        return;
    }

    const QString musicId = ui->localPage ? ui->localPage->getCurrentSelectedMusicId() : QString();
    if(musicId.trimmed().isEmpty())
    {
        QMessageBox::information(this, "提示", "请先在“音乐馆”页选中要删除的本地音乐。");
        return;
    }

    if(!musicList.removeMusicById(musicId))
    {
        QMessageBox::warning(this, "提示", "删除失败，未找到该音乐。");
        return;
    }

    QSqlQuery deleteMusic;
    deleteMusic.prepare("DELETE FROM MusicInfo WHERE musicId = ?");
    deleteMusic.addBindValue(musicId);
    if(!deleteMusic.exec())
    {
        qDebug()<<"删除音乐记录失败:"<<deleteMusic.lastError().text();
    }

    QSqlQuery deleteBehavior;
    deleteBehavior.prepare("DELETE FROM UserBehavior WHERE musicId = ?");
    deleteBehavior.addBindValue(musicId);
    deleteBehavior.exec();

    playList->clear();
    ui->localPage->addMusicToPlaylist(musicList, playList);
    applySearchFilter();
    refreshRecommendModule();
    QMessageBox::information(this, "提示", "本地音乐删除成功。");
}

void QQMusic::on_min_clicked()
{
    showMinimized();
}

void QQMusic::on_onlineMusicBtn_clicked()
{
    onBtFormClick(6);
}

void QQMusic::onRecItemClicked(const QString &query, const QString &musicId, const QString &targetUrl)
{
    if(query.trimmed().isEmpty() && targetUrl.trimmed().isEmpty())
    {
        return;
    }
    recordUserBehavior(musicId, "RECOMMEND_JUMP", 2.0, query.trimmed().isEmpty() ? targetUrl.trimmed() : query.trimmed());

    if(!targetUrl.trimmed().isEmpty())
    {
        QDesktopServices::openUrl(QUrl(targetUrl.trimmed()));
        return;
    }
    openThirdPartyMusicPage(query.trimmed());
}

