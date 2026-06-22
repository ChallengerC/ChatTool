#include "RegisterDialog.h"

#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QStackedWidget>
#include <QTimer>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>

RegisterDialog::RegisterDialog(QWidget* parent)
: QDialog(parent)
{
    setFixedSize(300, 500);
    setWindowTitle(QStringLiteral("ChatToolClient"));

    //
    stackedWidget_ = new QStackedWidget(this);

    // 注册表单页
    QWidget* page1 = new QWidget;
    setupPage1(page1);
    stackedWidget_->addWidget(page1);

    // 成功提示页
    QWidget* page2 = new QWidget;
    setupPage2(page2);
    stackedWidget_->addWidget(page2);

    stackedWidget_->setCurrentIndex(0);

    // 外层布局
    QVBoxLayout* outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(5, 5, 5, 5);
    outerLayout->addWidget(stackedWidget_);

    // 信号连接
    connect(passVisibleBtn_, &QPushButton::clicked,
            this, &RegisterDialog::onTogglePasswordVisible);
    connect(confirmVisibleBtn_, &QPushButton::clicked,
            this, &RegisterDialog::onToggleConfirmVisible);
    connect(sureBtn_, &QPushButton::clicked,
            this, &RegisterDialog::onSureClicked);
    connect(cancelBtn_, &QPushButton::clicked,
            this, &RegisterDialog::onCancelClicked);
    connect(returnBtn_, &QPushButton::clicked,
            this, &RegisterDialog::onReturnToLogin);

    // 自动返回定时器（5 秒后触发）
    returnTimer_ = new QTimer(this);
    returnTimer_->setSingleShot(true);
    returnTimer_->setInterval(5000);
    connect(returnTimer_, &QTimer::timeout,
            this, &RegisterDialog::onReturnToLogin);
}

void RegisterDialog::setupPage1(QWidget* page)
{
    // 错误提示标签
    errTipLabel_ = new QLabel(page);
    errTipLabel_->setFixedHeight(15);
    errTipLabel_->setAlignment(Qt::AlignCenter);

    // 表单网格布局 —— 标签列 + 输入框列对齐
    QGridLayout* formLayout = new QGridLayout;
    formLayout->setVerticalSpacing(14);
    formLayout->setHorizontalSpacing(6);

    // 注册用户名
    QLabel* userLb = new QLabel(QStringLiteral("注册用户名："), page);
    {
        userLb->setFixedHeight(25);
        registerUserEdit_ = new QLineEdit(page);
        registerUserEdit_->setFixedHeight(30);
    }
    formLayout->addWidget(userLb, 0, 0);
    formLayout->addWidget(registerUserEdit_, 0, 1);

    // 注册邮箱
    QLabel* emailLb = new QLabel(QStringLiteral("注册邮箱："), page);
    {
        emailLb->setFixedHeight(25);
        registerEmailEdit_ = new QLineEdit(page);
        registerEmailEdit_->setFixedHeight(30);
    }
    formLayout->addWidget(emailLb, 1, 0);
    formLayout->addWidget(registerEmailEdit_, 1, 1);

    // 注册密码
    QLabel* passLb = new QLabel(QStringLiteral("注册密码："), page);
    passLb->setFixedHeight(25);
    registerPasswordEdit_ = new QLineEdit(page);
    registerPasswordEdit_->setFixedHeight(30);
    registerPasswordEdit_->setEchoMode(QLineEdit::Password);
    passVisibleBtn_ = new QPushButton(QStringLiteral("*"), page);
    passVisibleBtn_->setFixedSize(20, 20);
    formLayout->addWidget(passLb, 2, 0);
    formLayout->addWidget(registerPasswordEdit_, 2, 1);
    formLayout->addWidget(passVisibleBtn_, 2, 2);

    // 确认密码
    QLabel* confirmLb = new QLabel(QStringLiteral("确认密码："), page);
    confirmLb->setFixedHeight(25);
    registerConfirmEdit_ = new QLineEdit(page);
    registerConfirmEdit_->setFixedHeight(30);
    registerConfirmEdit_->setEchoMode(QLineEdit::Password);
    confirmVisibleBtn_ = new QPushButton(QStringLiteral("*"), page);
    confirmVisibleBtn_->setFixedSize(20, 20);
    formLayout->addWidget(confirmLb, 3, 0);
    formLayout->addWidget(registerConfirmEdit_, 3, 1);
    formLayout->addWidget(confirmVisibleBtn_, 3, 2);

    // 验证码
    QLabel* verifyLb = new QLabel(QStringLiteral("验证码："), page);
    verifyLb->setFixedHeight(25);
    registerVerifyEdit_ = new QLineEdit(page);
    registerVerifyEdit_->setFixedHeight(30);
    registerVerifyEdit_->setMaximumWidth(100);
    getCodeBtn_ = new QPushButton(QStringLiteral("获取"), page);
    getCodeBtn_->setFixedSize(80, 30);
    formLayout->addWidget(verifyLb, 4, 0);
    formLayout->addWidget(registerVerifyEdit_, 4, 1);
    formLayout->addWidget(getCodeBtn_, 4, 2);

    // 设置列拉伸 —— 输入框列占用剩余空间
    formLayout->setColumnStretch(0, 0);
    formLayout->setColumnStretch(1, 1);
    formLayout->setColumnStretch(2, 0);

    // 确认 / 取消按钮
    sureBtn_ = new QPushButton(QStringLiteral("确认"), page);
    sureBtn_->setFixedSize(100, 30);
    cancelBtn_ = new QPushButton(QStringLiteral("取消"), page);
    cancelBtn_->setFixedSize(100, 30);
    QHBoxLayout* btnLayout = new QHBoxLayout;
    {
        btnLayout->addStretch();
        btnLayout->addWidget(sureBtn_);
        btnLayout->addStretch();
        btnLayout->addWidget(cancelBtn_);
        btnLayout->addStretch();
    }

    // 内层布局
    QVBoxLayout* mainLayout = new QVBoxLayout(page);
    {
        mainLayout->setContentsMargins(8, 10, 8, 10);
        mainLayout->addStretch();
        mainLayout->addWidget(errTipLabel_);
        mainLayout->addLayout(formLayout);
        mainLayout->addStretch();
        mainLayout->addLayout(btnLayout);
        mainLayout->addStretch();
    }
}

void RegisterDialog::setupPage2(QWidget* page)
{
    // 成功提示
    tipLabel_ = new QLabel(QStringLiteral("注册成功，5 s后返回登录"), page);
    tipLabel_->setAlignment(Qt::AlignCenter);

    tip2Label_ = new QLabel(QStringLiteral("可点击返回按钮直接返回登录界面"), page);
    tip2Label_->setAlignment(Qt::AlignCenter);

    // 返回登录按钮
    returnBtn_ = new QPushButton(QStringLiteral("返回登录"), page);
    returnBtn_->setFixedSize(100, 30);
    QHBoxLayout* returnLayout = new QHBoxLayout;
    {
        returnLayout->addStretch();
        returnLayout->addWidget(returnBtn_);
        returnLayout->addStretch();
    }

    // 内层布局
    QVBoxLayout* mainLayout = new QVBoxLayout(page);
    {
        mainLayout->setContentsMargins(8, 10, 8, 10);
        mainLayout->addStretch();
        mainLayout->addWidget(tipLabel_);
        mainLayout->addWidget(tip2Label_);
        mainLayout->addStretch();
        mainLayout->addLayout(returnLayout);
        mainLayout->addStretch();
    }
}

void RegisterDialog::onTogglePasswordVisible()
{
    if (registerPasswordEdit_->echoMode() == QLineEdit::Password)
    {
        registerPasswordEdit_->setEchoMode(QLineEdit::Normal);
        passVisibleBtn_->setText(QStringLiteral("O"));
    }
    else
    {
        registerPasswordEdit_->setEchoMode(QLineEdit::Password);
        passVisibleBtn_->setText(QStringLiteral("*"));
    }
}

void RegisterDialog::onToggleConfirmVisible()
{
    if (registerConfirmEdit_->echoMode() == QLineEdit::Password)
    {
        registerConfirmEdit_->setEchoMode(QLineEdit::Normal);
        confirmVisibleBtn_->setText(QStringLiteral("O"));
    }
    else
    {
        registerConfirmEdit_->setEchoMode(QLineEdit::Password);
        confirmVisibleBtn_->setText(QStringLiteral("*"));
    }
}

void RegisterDialog::onSureClicked()
{
    // 表单校验
    if (registerUserEdit_->text().trimmed().isEmpty())
    {
        errTipLabel_->setText(QStringLiteral("用户名不能为空"));
        return;
    }
    if (registerEmailEdit_->text().trimmed().isEmpty())
    {
        errTipLabel_->setText(QStringLiteral("邮箱不能为空"));
        return;
    }
    if (registerPasswordEdit_->text().isEmpty())
    {
        errTipLabel_->setText(QStringLiteral("密码不能为空"));
        return;
    }
    if (registerPasswordEdit_->text() != registerConfirmEdit_->text())
    {
        errTipLabel_->setText(QStringLiteral("两次密码输入不一致"));
        return;
    }
    if (registerVerifyEdit_->text().trimmed().isEmpty())
    {
        errTipLabel_->setText(QStringLiteral("验证码不能为空"));
        return;
    }

    // 注册成功，跳转成功页
    errTipLabel_->clear();
    stackedWidget_->setCurrentIndex(1);
    returnTimer_->start();
}

void RegisterDialog::onCancelClicked()
{
    reject();
}

void RegisterDialog::onReturnToLogin()
{
    returnTimer_->stop();
    accept();
}
