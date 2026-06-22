/**
 * @file LoginDialog.h
 * @brief 登录界面
 */

#ifndef _LOGIN_DIALOG_H_
#define _LOGIN_DIALOG_H_

#include <QDialog>

class QLabel;
class QLineEdit;
class QPushButton;

class LoginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LoginDialog(QWidget *parent = nullptr);

private:
    QLabel*      errorLabel_   = nullptr; // 错误提示标签
    QLabel*      headLabel_    = nullptr; // 头像展示标签
    QWidget*     headWidget_   = nullptr; // 头像容器
    QLineEdit*   userEdit_     = nullptr; // 用户名输入框
    QLineEdit*   emailEdit_    = nullptr; // 邮箱输入框
    QLineEdit*   passwordEdit_ = nullptr; // 密码输入框
    QPushButton* loginBtn_     = nullptr; // 登录按钮
    QPushButton* registerBtn_  = nullptr; // 注册按钮
};

#endif // !_LOGIN_DIALOG_H_
