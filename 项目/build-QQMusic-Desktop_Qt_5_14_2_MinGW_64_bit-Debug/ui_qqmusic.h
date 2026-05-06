/********************************************************************************
** Form generated from reading UI file 'qqmusic.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_QQMUSIC_H
#define UI_QQMUSIC_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <btform.h>
#include <commonpage.h>
#include <musicslider.h>
#include <recbox.h>

QT_BEGIN_NAMESPACE

class Ui_QQMusic
{
public:
    QVBoxLayout *verticalLayout;
    QWidget *background;
    QVBoxLayout *verticalLayout_2;
    QWidget *head;
    QHBoxLayout *horizontalLayout;
    QWidget *headLeft;
    QHBoxLayout *horizontalLayout_2;
    QLabel *logo;
    QWidget *headRight;
    QHBoxLayout *horizontalLayout_3;
    QWidget *searchBox;
    QHBoxLayout *horizontalLayout_4;
    QLineEdit *lineEdit;
    QWidget *settingBox;
    QHBoxLayout *horizontalLayout_5;
    QSpacerItem *horizontalSpacer;
    QPushButton *onlineMusicBtn;
    QPushButton *skin;
    QPushButton *min;
    QPushButton *max;
    QPushButton *quit;
    QWidget *body;
    QHBoxLayout *horizontalLayout_6;
    QWidget *bodyLeft;
    QVBoxLayout *verticalLayout_3;
    QWidget *leftBox;
    QVBoxLayout *verticalLayout_4;
    QWidget *onlineMusic;
    QVBoxLayout *verticalLayout_6;
    BtForm *rec;
    QWidget *myMusic;
    QVBoxLayout *verticalLayout_5;
    QLabel *myMusicText;
    BtForm *like;
    BtForm *local;
    BtForm *recent;
    QSpacerItem *verticalSpacer;
    QWidget *bodyRight;
    QVBoxLayout *verticalLayout_7;
    QStackedWidget *stackedWidget;
    QWidget *recPage;
    QScrollArea *scrollArea;
    QWidget *scrollAreaWidgetContents_2;
    QVBoxLayout *verticalLayout_8;
    QLabel *recText;
    QLabel *recMusicText;
    RecBox *recMusicBox;
    QLabel *supplyMusicText;
    RecBox *supplyMuscBox;
    QWidget *radioPage;
    QLabel *label_2;
    QWidget *musicPage;
    QLabel *label_3;
    CommonPage *likePage;
    CommonPage *localPage;
    CommonPage *recentPage;
    MusicSlider *progressBar;
    QWidget *controlBox;
    QHBoxLayout *horizontalLayout_7;
    QWidget *play1;
    QGridLayout *gridLayout;
    QLabel *musicCover;
    QLabel *musicName;
    QLabel *musicSinger;
    QWidget *play2;
    QHBoxLayout *horizontalLayout_8;
    QPushButton *playMode;
    QPushButton *playUp;
    QPushButton *play;
    QPushButton *playDown;
    QPushButton *volume;
    QPushButton *addLocal;
    QWidget *play3;
    QHBoxLayout *horizontalLayout_9;
    QLabel *labelNull;
    QLabel *currentTime;
    QLabel *line;
    QLabel *totalTime;
    QPushButton *lrcWord;

    void setupUi(QWidget *QQMusic)
    {
        if (QQMusic->objectName().isEmpty())
            QQMusic->setObjectName(QString::fromUtf8("QQMusic"));
        QQMusic->resize(1040, 700);
        verticalLayout = new QVBoxLayout(QQMusic);
        verticalLayout->setSpacing(6);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(9, 9, 9, 9);
        background = new QWidget(QQMusic);
        background->setObjectName(QString::fromUtf8("background"));
        verticalLayout_2 = new QVBoxLayout(background);
        verticalLayout_2->setSpacing(0);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(0, 0, 0, 0);
        head = new QWidget(background);
        head->setObjectName(QString::fromUtf8("head"));
        head->setMinimumSize(QSize(0, 80));
        head->setMaximumSize(QSize(16777215, 80));
        head->setStyleSheet(QString::fromUtf8(""));
        horizontalLayout = new QHBoxLayout(head);
        horizontalLayout->setSpacing(0);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        headLeft = new QWidget(head);
        headLeft->setObjectName(QString::fromUtf8("headLeft"));
        headLeft->setMinimumSize(QSize(200, 0));
        headLeft->setMaximumSize(QSize(200, 16777215));
        headLeft->setStyleSheet(QString::fromUtf8("#headLeft\n"
"{\n"
"    background-color:#f0f0f0;\n"
"}"));
        horizontalLayout_2 = new QHBoxLayout(headLeft);
        horizontalLayout_2->setSpacing(0);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        horizontalLayout_2->setContentsMargins(0, 0, 0, 0);
        logo = new QLabel(headLeft);
        logo->setObjectName(QString::fromUtf8("logo"));
        logo->setStyleSheet(QString::fromUtf8("#logo\n"
"{\n"
"     background-repeat:no-repeat;\n"
"     background-image:url(:/images/Logo.png);\n"
"     background-position:center center;\n"
"}"));

        horizontalLayout_2->addWidget(logo);


        horizontalLayout->addWidget(headLeft);

        headRight = new QWidget(head);
        headRight->setObjectName(QString::fromUtf8("headRight"));
        headRight->setStyleSheet(QString::fromUtf8("#headRight\n"
"{\n"
"    background-color:#F5F5F5;   /*\350\256\276\347\275\256\350\203\214\346\231\257\351\242\234\350\211\262*/\n"
"}"));
        horizontalLayout_3 = new QHBoxLayout(headRight);
        horizontalLayout_3->setSpacing(0);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        horizontalLayout_3->setContentsMargins(0, 0, 0, 0);
        searchBox = new QWidget(headRight);
        searchBox->setObjectName(QString::fromUtf8("searchBox"));
        searchBox->setMinimumSize(QSize(300, 0));
        searchBox->setMaximumSize(QSize(300, 16777215));
        searchBox->setStyleSheet(QString::fromUtf8(""));
        horizontalLayout_4 = new QHBoxLayout(searchBox);
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        lineEdit = new QLineEdit(searchBox);
        lineEdit->setObjectName(QString::fromUtf8("lineEdit"));
        lineEdit->setMinimumSize(QSize(0, 35));
        lineEdit->setStyleSheet(QString::fromUtf8("#lineEdit\n"
"{\n"
"    background-color:#E3E3E3;\n"
"    border-radius:17px;   /*\346\220\234\347\264\242\346\241\206\350\256\276\347\275\256\345\234\206\350\247\222\346\225\210\346\236\234*/\n"
"    padding-left:17px;     /*\346\226\207\345\255\227\345\210\260\346\220\234\347\264\242\346\241\206\345\267\246\344\276\247\350\276\271\350\267\235*/\n"
"}"));

        horizontalLayout_4->addWidget(lineEdit);


        horizontalLayout_3->addWidget(searchBox);

        settingBox = new QWidget(headRight);
        settingBox->setObjectName(QString::fromUtf8("settingBox"));
        settingBox->setStyleSheet(QString::fromUtf8("QPushButton\n"
"{\n"
"        background-repeat:no-repeat;\n"
"        background-position: center center;\n"
"        border:none;\n"
"}\n"
"\n"
"QPushButton:hover\n"
"{\n"
"     background-color:rgba(230, 0, 0, 0.5);\n"
"}"));
        horizontalLayout_5 = new QHBoxLayout(settingBox);
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        horizontalSpacer = new QSpacerItem(458, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout_5->addItem(horizontalSpacer);

        onlineMusicBtn = new QPushButton(settingBox);
        onlineMusicBtn->setObjectName(QString::fromUtf8("onlineMusicBtn"));
        onlineMusicBtn->setMinimumSize(QSize(84, 30));
        onlineMusicBtn->setMaximumSize(QSize(84, 30));
        onlineMusicBtn->setStyleSheet(QString::fromUtf8("#onlineMusicBtn\n"
"{\n"
"    color:#222222;\n"
"    font-size:12px;\n"
"    border:1px solid #D0D0D0;\n"
"    border-radius:4px;\n"
"    background-color:#F5F5F5;\n"
"}\n"
"#onlineMusicBtn:hover\n"
"{\n"
"    background-color:#E9E9E9;\n"
"}"));

        horizontalLayout_5->addWidget(onlineMusicBtn);

        skin = new QPushButton(settingBox);
        skin->setObjectName(QString::fromUtf8("skin"));
        skin->setMinimumSize(QSize(30, 30));
        skin->setMaximumSize(QSize(30, 30));
        skin->setStyleSheet(QString::fromUtf8("#skin\n"
"{\n"
"    background-image:url(:/images/skin.png);\n"
"}"));

        horizontalLayout_5->addWidget(skin);

        min = new QPushButton(settingBox);
        min->setObjectName(QString::fromUtf8("min"));
        min->setMinimumSize(QSize(30, 30));
        min->setMaximumSize(QSize(30, 30));
        min->setStyleSheet(QString::fromUtf8("#min\n"
"{\n"
"    background-image:url(:/images/min.png);\n"
"}"));

        horizontalLayout_5->addWidget(min);

        max = new QPushButton(settingBox);
        max->setObjectName(QString::fromUtf8("max"));
        max->setMinimumSize(QSize(30, 30));
        max->setMaximumSize(QSize(30, 30));
        max->setStyleSheet(QString::fromUtf8("#max\n"
"{\n"
"    background-image:url(:/images/max.png);\n"
"}"));

        horizontalLayout_5->addWidget(max);

        quit = new QPushButton(settingBox);
        quit->setObjectName(QString::fromUtf8("quit"));
        quit->setMinimumSize(QSize(30, 30));
        quit->setMaximumSize(QSize(30, 30));
        quit->setStyleSheet(QString::fromUtf8("#quit\n"
"{\n"
"    background-image:url(:/images/quit.png);\n"
"}"));

        horizontalLayout_5->addWidget(quit);


        horizontalLayout_3->addWidget(settingBox);


        horizontalLayout->addWidget(headRight);


        verticalLayout_2->addWidget(head);

        body = new QWidget(background);
        body->setObjectName(QString::fromUtf8("body"));
        body->setStyleSheet(QString::fromUtf8(""));
        horizontalLayout_6 = new QHBoxLayout(body);
        horizontalLayout_6->setSpacing(0);
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        horizontalLayout_6->setContentsMargins(0, 0, 0, 0);
        bodyLeft = new QWidget(body);
        bodyLeft->setObjectName(QString::fromUtf8("bodyLeft"));
        bodyLeft->setMinimumSize(QSize(200, 0));
        bodyLeft->setMaximumSize(QSize(200, 16777215));
        bodyLeft->setStyleSheet(QString::fromUtf8("#bodyLeft\n"
"{\n"
"    background-color:#F0F0F0;\n"
"}"));
        verticalLayout_3 = new QVBoxLayout(bodyLeft);
        verticalLayout_3->setSpacing(0);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        verticalLayout_3->setContentsMargins(0, 0, 0, 0);
        leftBox = new QWidget(bodyLeft);
        leftBox->setObjectName(QString::fromUtf8("leftBox"));
        leftBox->setMinimumSize(QSize(0, 400));
        leftBox->setMaximumSize(QSize(16777215, 400));
        leftBox->setStyleSheet(QString::fromUtf8(""));
        verticalLayout_4 = new QVBoxLayout(leftBox);
        verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
        verticalLayout_4->setContentsMargins(-1, -1, 0, -1);
        onlineMusic = new QWidget(leftBox);
        onlineMusic->setObjectName(QString::fromUtf8("onlineMusic"));
        onlineMusic->setStyleSheet(QString::fromUtf8(""));
        verticalLayout_6 = new QVBoxLayout(onlineMusic);
        verticalLayout_6->setObjectName(QString::fromUtf8("verticalLayout_6"));
        rec = new BtForm(onlineMusic);
        rec->setObjectName(QString::fromUtf8("rec"));
        rec->setStyleSheet(QString::fromUtf8(""));

        verticalLayout_6->addWidget(rec);


        verticalLayout_4->addWidget(onlineMusic);

        myMusic = new QWidget(leftBox);
        myMusic->setObjectName(QString::fromUtf8("myMusic"));
        myMusic->setStyleSheet(QString::fromUtf8(""));
        verticalLayout_5 = new QVBoxLayout(myMusic);
        verticalLayout_5->setObjectName(QString::fromUtf8("verticalLayout_5"));
        myMusicText = new QLabel(myMusic);
        myMusicText->setObjectName(QString::fromUtf8("myMusicText"));

        verticalLayout_5->addWidget(myMusicText);

        like = new BtForm(myMusic);
        like->setObjectName(QString::fromUtf8("like"));

        verticalLayout_5->addWidget(like);

        local = new BtForm(myMusic);
        local->setObjectName(QString::fromUtf8("local"));

        verticalLayout_5->addWidget(local);

        recent = new BtForm(myMusic);
        recent->setObjectName(QString::fromUtf8("recent"));

        verticalLayout_5->addWidget(recent);


        verticalLayout_4->addWidget(myMusic);


        verticalLayout_3->addWidget(leftBox);

        verticalSpacer = new QSpacerItem(20, 231, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout_3->addItem(verticalSpacer);


        horizontalLayout_6->addWidget(bodyLeft);

        bodyRight = new QWidget(body);
        bodyRight->setObjectName(QString::fromUtf8("bodyRight"));
        bodyRight->setStyleSheet(QString::fromUtf8("#bodyRight\n"
"{\n"
"     background-color:#F5F5F5\n"
"}"));
        verticalLayout_7 = new QVBoxLayout(bodyRight);
        verticalLayout_7->setSpacing(0);
        verticalLayout_7->setObjectName(QString::fromUtf8("verticalLayout_7"));
        verticalLayout_7->setContentsMargins(0, 0, 5, 0);
        stackedWidget = new QStackedWidget(bodyRight);
        stackedWidget->setObjectName(QString::fromUtf8("stackedWidget"));
        recPage = new QWidget();
        recPage->setObjectName(QString::fromUtf8("recPage"));
        scrollArea = new QScrollArea(recPage);
        scrollArea->setObjectName(QString::fromUtf8("scrollArea"));
        scrollArea->setGeometry(QRect(0, 0, 810, 510));
        scrollArea->setStyleSheet(QString::fromUtf8("QScrollBar:vertical\n"
"{\n"
"    border:none;\n"
"    width: 10px;\n"
"    background-color:#FFFFFF;\n"
"    margin: 0px 0px 0px 0px;\n"
"}\n"
"\n"
"QScrollBar::handle:vertical\n"
"{\n"
"    width:10px;\n"
"    background-color:#E3E3E3;\n"
"    border-radius:5px;\n"
"    min-height: 20px;\n"
"}\n"
""));
        scrollArea->setWidgetResizable(true);
        scrollAreaWidgetContents_2 = new QWidget();
        scrollAreaWidgetContents_2->setObjectName(QString::fromUtf8("scrollAreaWidgetContents_2"));
        scrollAreaWidgetContents_2->setGeometry(QRect(0, 0, 808, 508));
        verticalLayout_8 = new QVBoxLayout(scrollAreaWidgetContents_2);
        verticalLayout_8->setObjectName(QString::fromUtf8("verticalLayout_8"));
        recText = new QLabel(scrollAreaWidgetContents_2);
        recText->setObjectName(QString::fromUtf8("recText"));
        recText->setMinimumSize(QSize(0, 50));
        recText->setMaximumSize(QSize(16777215, 50));
        QFont font;
        font.setPointSize(18);
        recText->setFont(font);

        verticalLayout_8->addWidget(recText);

        recMusicText = new QLabel(scrollAreaWidgetContents_2);
        recMusicText->setObjectName(QString::fromUtf8("recMusicText"));
        recMusicText->setMinimumSize(QSize(0, 30));
        recMusicText->setMaximumSize(QSize(16777215, 30));
        QFont font1;
        font1.setPointSize(14);
        recMusicText->setFont(font1);

        verticalLayout_8->addWidget(recMusicText);

        recMusicBox = new RecBox(scrollAreaWidgetContents_2);
        recMusicBox->setObjectName(QString::fromUtf8("recMusicBox"));

        verticalLayout_8->addWidget(recMusicBox);

        supplyMusicText = new QLabel(scrollAreaWidgetContents_2);
        supplyMusicText->setObjectName(QString::fromUtf8("supplyMusicText"));
        supplyMusicText->setMinimumSize(QSize(0, 30));
        supplyMusicText->setMaximumSize(QSize(16777215, 30));
        supplyMusicText->setFont(font1);

        verticalLayout_8->addWidget(supplyMusicText);

        supplyMuscBox = new RecBox(scrollAreaWidgetContents_2);
        supplyMuscBox->setObjectName(QString::fromUtf8("supplyMuscBox"));

        verticalLayout_8->addWidget(supplyMuscBox);

        scrollArea->setWidget(scrollAreaWidgetContents_2);
        stackedWidget->addWidget(recPage);
        radioPage = new QWidget();
        radioPage->setObjectName(QString::fromUtf8("radioPage"));
        label_2 = new QLabel(radioPage);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(310, 140, 54, 12));
        stackedWidget->addWidget(radioPage);
        musicPage = new QWidget();
        musicPage->setObjectName(QString::fromUtf8("musicPage"));
        label_3 = new QLabel(musicPage);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setGeometry(QRect(380, 270, 54, 12));
        stackedWidget->addWidget(musicPage);
        likePage = new CommonPage();
        likePage->setObjectName(QString::fromUtf8("likePage"));
        stackedWidget->addWidget(likePage);
        localPage = new CommonPage();
        localPage->setObjectName(QString::fromUtf8("localPage"));
        stackedWidget->addWidget(localPage);
        recentPage = new CommonPage();
        recentPage->setObjectName(QString::fromUtf8("recentPage"));
        stackedWidget->addWidget(recentPage);

        verticalLayout_7->addWidget(stackedWidget);

        progressBar = new MusicSlider(bodyRight);
        progressBar->setObjectName(QString::fromUtf8("progressBar"));
        progressBar->setMinimumSize(QSize(0, 30));
        progressBar->setMaximumSize(QSize(16777215, 30));
        progressBar->setStyleSheet(QString::fromUtf8(""));

        verticalLayout_7->addWidget(progressBar);

        controlBox = new QWidget(bodyRight);
        controlBox->setObjectName(QString::fromUtf8("controlBox"));
        controlBox->setMinimumSize(QSize(0, 60));
        controlBox->setMaximumSize(QSize(16777215, 60));
        controlBox->setStyleSheet(QString::fromUtf8(""));
        horizontalLayout_7 = new QHBoxLayout(controlBox);
        horizontalLayout_7->setSpacing(0);
        horizontalLayout_7->setObjectName(QString::fromUtf8("horizontalLayout_7"));
        horizontalLayout_7->setContentsMargins(0, 0, 0, 5);
        play1 = new QWidget(controlBox);
        play1->setObjectName(QString::fromUtf8("play1"));
        play1->setStyleSheet(QString::fromUtf8(""));
        gridLayout = new QGridLayout(play1);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(-1, 0, -1, -1);
        musicCover = new QLabel(play1);
        musicCover->setObjectName(QString::fromUtf8("musicCover"));
        musicCover->setMinimumSize(QSize(60, 60));
        musicCover->setMaximumSize(QSize(60, 60));

        gridLayout->addWidget(musicCover, 0, 0, 2, 1);

        musicName = new QLabel(play1);
        musicName->setObjectName(QString::fromUtf8("musicName"));

        gridLayout->addWidget(musicName, 0, 1, 1, 1);

        musicSinger = new QLabel(play1);
        musicSinger->setObjectName(QString::fromUtf8("musicSinger"));

        gridLayout->addWidget(musicSinger, 1, 1, 1, 1);


        horizontalLayout_7->addWidget(play1);

        play2 = new QWidget(controlBox);
        play2->setObjectName(QString::fromUtf8("play2"));
        play2->setStyleSheet(QString::fromUtf8("QPushButton\n"
"{\n"
"    border:none;\n"
"    background-repeat:no-repeat;\n"
"    background-position:center center;\n"
"}\n"
"\n"
"QPushButton:hover\n"
"{\n"
"    background-color:rgba(220, 220, 220, 0.5);\n"
"}"));
        horizontalLayout_8 = new QHBoxLayout(play2);
        horizontalLayout_8->setObjectName(QString::fromUtf8("horizontalLayout_8"));
        playMode = new QPushButton(play2);
        playMode->setObjectName(QString::fromUtf8("playMode"));
        playMode->setMinimumSize(QSize(30, 30));
        playMode->setMaximumSize(QSize(30, 30));
        playMode->setStyleSheet(QString::fromUtf8(""));

        horizontalLayout_8->addWidget(playMode);

        playUp = new QPushButton(play2);
        playUp->setObjectName(QString::fromUtf8("playUp"));
        playUp->setMinimumSize(QSize(30, 30));
        playUp->setMaximumSize(QSize(30, 30));
        playUp->setStyleSheet(QString::fromUtf8("#playUp\n"
"{\n"
"    background-image:url(:/images/up.png);\n"
"}"));

        horizontalLayout_8->addWidget(playUp);

        play = new QPushButton(play2);
        play->setObjectName(QString::fromUtf8("play"));
        play->setMinimumSize(QSize(30, 30));
        play->setMaximumSize(QSize(30, 30));
        play->setStyleSheet(QString::fromUtf8(""));

        horizontalLayout_8->addWidget(play);

        playDown = new QPushButton(play2);
        playDown->setObjectName(QString::fromUtf8("playDown"));
        playDown->setMinimumSize(QSize(30, 30));
        playDown->setMaximumSize(QSize(30, 30));
        playDown->setStyleSheet(QString::fromUtf8("#playDown\n"
"{\n"
"    background-image:url(:/images/down.png);\n"
"}"));

        horizontalLayout_8->addWidget(playDown);

        volume = new QPushButton(play2);
        volume->setObjectName(QString::fromUtf8("volume"));
        volume->setMinimumSize(QSize(30, 30));
        volume->setMaximumSize(QSize(30, 30));
        volume->setStyleSheet(QString::fromUtf8("#volume\n"
"{\n"
"    background-image:url(:/images/volumn.png);\n"
"}"));

        horizontalLayout_8->addWidget(volume);

        addLocal = new QPushButton(play2);
        addLocal->setObjectName(QString::fromUtf8("addLocal"));
        addLocal->setMinimumSize(QSize(30, 30));
        addLocal->setMaximumSize(QSize(30, 30));
        addLocal->setStyleSheet(QString::fromUtf8("#addLocal\n"
"{\n"
"    background-image:url(:/images/add.png);\n"
"}"));

        horizontalLayout_8->addWidget(addLocal);


        horizontalLayout_7->addWidget(play2);

        play3 = new QWidget(controlBox);
        play3->setObjectName(QString::fromUtf8("play3"));
        play3->setStyleSheet(QString::fromUtf8(""));
        horizontalLayout_9 = new QHBoxLayout(play3);
        horizontalLayout_9->setObjectName(QString::fromUtf8("horizontalLayout_9"));
        labelNull = new QLabel(play3);
        labelNull->setObjectName(QString::fromUtf8("labelNull"));

        horizontalLayout_9->addWidget(labelNull);

        currentTime = new QLabel(play3);
        currentTime->setObjectName(QString::fromUtf8("currentTime"));
        currentTime->setMaximumSize(QSize(40, 16777215));

        horizontalLayout_9->addWidget(currentTime);

        line = new QLabel(play3);
        line->setObjectName(QString::fromUtf8("line"));
        line->setMaximumSize(QSize(10, 16777215));

        horizontalLayout_9->addWidget(line);

        totalTime = new QLabel(play3);
        totalTime->setObjectName(QString::fromUtf8("totalTime"));
        totalTime->setMaximumSize(QSize(40, 16777215));

        horizontalLayout_9->addWidget(totalTime);

        lrcWord = new QPushButton(play3);
        lrcWord->setObjectName(QString::fromUtf8("lrcWord"));
        lrcWord->setMinimumSize(QSize(30, 30));
        lrcWord->setMaximumSize(QSize(30, 30));
        lrcWord->setStyleSheet(QString::fromUtf8("#lrcWord:hover\n"
"{\n"
"    background-color:rgba(220, 220, 220, 0.5);\n"
"}\n"
"\n"
"#lrcWord\n"
"{\n"
"    border : none;\n"
"    background-image:url(\":/images/ci.png\");\n"
"    background-repeat:no-repeat;\n"
"    background-position: center center;\n"
"}\n"
"\n"
""));

        horizontalLayout_9->addWidget(lrcWord);


        horizontalLayout_7->addWidget(play3);


        verticalLayout_7->addWidget(controlBox);


        horizontalLayout_6->addWidget(bodyRight);


        verticalLayout_2->addWidget(body);


        verticalLayout->addWidget(background);


        retranslateUi(QQMusic);

        QMetaObject::connectSlotsByName(QQMusic);
    } // setupUi

    void retranslateUi(QWidget *QQMusic)
    {
        QQMusic->setWindowTitle(QCoreApplication::translate("QQMusic", "QQMusic", nullptr));
        logo->setText(QString());
        onlineMusicBtn->setText(QCoreApplication::translate("QQMusic", "\345\234\250\347\272\277\351\237\263\344\271\220", nullptr));
        skin->setText(QString());
        min->setText(QString());
        max->setText(QString());
        quit->setText(QString());
        myMusicText->setText(QCoreApplication::translate("QQMusic", "\346\210\221\347\232\204\351\237\263\344\271\220", nullptr));
        recText->setText(QCoreApplication::translate("QQMusic", "\346\216\250\350\215\220", nullptr));
        recMusicText->setText(QCoreApplication::translate("QQMusic", "\344\273\212\346\227\245\344\270\272\344\275\240\346\216\250\350\215\220", nullptr));
        supplyMusicText->setText(QCoreApplication::translate("QQMusic", "\344\275\240\347\232\204\351\237\263\344\271\220\350\241\245\347\273\231", nullptr));
        label_2->setText(QCoreApplication::translate("QQMusic", "page2", nullptr));
        label_3->setText(QCoreApplication::translate("QQMusic", "page3", nullptr));
        musicCover->setText(QCoreApplication::translate("QQMusic", "\345\233\276\347\211\207", nullptr));
        musicName->setText(QCoreApplication::translate("QQMusic", "\346\255\214\345\220\215", nullptr));
        musicSinger->setText(QCoreApplication::translate("QQMusic", "\346\255\214\346\211\213", nullptr));
        playMode->setText(QString());
        playUp->setText(QString());
        play->setText(QString());
        playDown->setText(QString());
        volume->setText(QString());
        addLocal->setText(QString());
        labelNull->setText(QString());
        currentTime->setText(QCoreApplication::translate("QQMusic", "00:00", nullptr));
        line->setText(QCoreApplication::translate("QQMusic", "/", nullptr));
        totalTime->setText(QCoreApplication::translate("QQMusic", "00:00", nullptr));
        lrcWord->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class QQMusic: public Ui_QQMusic {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_QQMUSIC_H
