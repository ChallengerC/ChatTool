/**
 * @file RegisterDialog.h
 * @brief 注册界面
 */

#ifndef _REGISTER_DIALOG_H_
#define _REGISTER_DIALOG_H_

#include <QDialog>

class QLabel;
class QLineEdit;
class QPushButton;
class QStackedWidget;
class QTimer;

class RegisterDialog : public QDialog
{
    Q_OBJECT

public:
    explicit RegisterDialog(QWidget* parent = nullptr);

private slots:
    void onTogglePasswordVisible();   // 切换密码可见性
    void onToggleConfirmVisible();    // 切换确认密码可见性
    void onSureClicked();             // 确认注册
    void onCancelClicked();           // 取消注册
    void onReturnToLogin();           // 返回登录界面

private:
    void setupPage1(QWidget* page);   // 构建注册表单页
    void setupPage2(QWidget* page);   // 构建成功提示页

    // 页面容器
    QStackedWidget* stackedWidget_ = nullptr;

    // 注册表单页
    QLabel*        errTipLabel_          = nullptr; // 错误提示标签
    QLineEdit*     registerUserEdit_     = nullptr; // 注册用户名输入框
    QLineEdit*     registerEmailEdit_    = nullptr; // 注册邮箱输入框
    QLineEdit*     registerPasswordEdit_ = nullptr; // 注册密码输入框
    QPushButton*   passVisibleBtn_       = nullptr; // 密码可见性切换
    QLineEdit*     registerConfirmEdit_  = nullptr; // 确认密码输入框
    QPushButton*   confirmVisibleBtn_    = nullptr; // 确认密码可见性切换
    QLineEdit*     registerVerifyEdit_   = nullptr; // 验证码输入框
    QPushButton*   getCodeBtn_           = nullptr; // 获取验证码按钮
    QPushButton*   sureBtn_              = nullptr; // 确认按钮
    QPushButton*   cancelBtn_            = nullptr; // 取消按钮

    // 成功提示页
    QLabel*        tipLabel_  = nullptr; // 成功提示标签
    QLabel*        tip2Label_ = nullptr; // 次要提示标签
    QPushButton*   returnBtn_ = nullptr; // 返回登录按钮

    // 自动返回定时器
    QTimer* returnTimer_ = nullptr; // 自动返回登录定时器
};

#endif // !_REGISTER_DIALOG_H_
