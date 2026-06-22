#include "LoginDialog.h"
#include "GUI/RegisterDialog.h"

#include <QCoreApplication>
#include <QDir>
#include <QLabel>
#include <QLineEdit>
#include <QPixmap>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>

LoginDialog::LoginDialog(QWidget* parent)
: QDialog(parent)
{
    setFixedSize(300, 500);
    setWindowTitle(QStringLiteral("ChatToolClient"));

    // 错误提示标签
    errorLabel_ = new QLabel(this);
    errorLabel_->setFixedHeight(15);
    errorLabel_->setAlignment(Qt::AlignCenter);

    // 头像展示标签
    headLabel_ = new QLabel(this);
    headLabel_->setFixedSize(200, 200);
    headLabel_->setScaledContents(true);

    // 加载头像图片（从可执行文件位置向上找到项目根目录下的 data/）
    QString imagePath = QDir::cleanPath(QCoreApplication::applicationDirPath() + "/../../../data/loginhead.png");
    QPixmap headPixmap(imagePath);
    if (!headPixmap.isNull())
    {
        headLabel_->setPixmap(headPixmap);
    }

    // 外层容器，给头像上下各留 15px 余量
    headWidget_ = new QWidget(this);
    headWidget_->setMinimumSize(200, 230);

    // 头像布局
    QGridLayout* gridLayout = new QGridLayout(headWidget_);
    gridLayout->addWidget(headLabel_, 1, 0);

    // 邮箱输入
    QLabel* emailLb = new QLabel(QStringLiteral("邮箱："), this);
    {
        emailLb->setFixedHeight(25);
        emailEdit_ = new QLineEdit(this);
        emailEdit_->setFixedHeight(30);
    }
    QHBoxLayout* emailLayout = new QHBoxLayout;
    {
        emailLayout->addWidget(emailLb);
        emailLayout->addWidget(emailEdit_);
        emailLayout->addSpacing(25);
    }

    // 密码输入行
    QLabel* passLb = new QLabel(QStringLiteral("密码："), this);
    passLb->setFixedHeight(25);
    passwordEdit_ = new QLineEdit(this);
    passwordEdit_->setFixedHeight(30);
    passwordEdit_->setEchoMode(QLineEdit::Password);
    QHBoxLayout* passLayout = new QHBoxLayout;
    {
        passLayout->addWidget(passLb);
        passLayout->addWidget(passwordEdit_);
        passLayout->addSpacing(25);
    }

    // 登录按钮
    loginBtn_ = new QPushButton(QStringLiteral("登录"), this);
    loginBtn_->setFixedSize(100, 30);
    QHBoxLayout* loginLayout = new QHBoxLayout;
    {
        loginLayout->addStretch();
        loginLayout->addWidget(loginBtn_);
        loginLayout->addStretch();
    }

    // 注册按钮 
    registerBtn_ = new QPushButton(QStringLiteral("注册"), this);
    registerBtn_->setFixedSize(100, 30);
    QHBoxLayout* regLayout = new QHBoxLayout;
    {
        regLayout->addStretch();
        regLayout->addWidget(registerBtn_);
        regLayout->addStretch();
    }

    // 内层布局 —— 带 5px 内边距
    QVBoxLayout* mainLayout = new QVBoxLayout;
    {
        mainLayout->setContentsMargins(5, 5, 5, 5);
        mainLayout->addWidget(errorLabel_);
        mainLayout->addWidget(headWidget_);
        mainLayout->addSpacing(40);
        mainLayout->addLayout(emailLayout);
        mainLayout->addLayout(passLayout);
        mainLayout->addSpacing(40);
        mainLayout->addLayout(loginLayout);
        mainLayout->addLayout(regLayout);
        mainLayout->addStretch();
    }

    // 外层布局 —— 套到 Dialog 上
    QVBoxLayout* outerLayout = new QVBoxLayout(this);
    outerLayout->addLayout(mainLayout);

    // 注册按钮 —— 打开注册界面
    connect(registerBtn_, &QPushButton::clicked, this, [this]()
    {
        hide();
        RegisterDialog regDialog;
        regDialog.exec();
        show();
    });
}
