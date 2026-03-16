"""
邮件发送子模块

整体功能：
- 将与邮件发送相关的功能拆分成独立模块（mailer、差异比对、HTML 渲染等）。
- 为 homework_mail_sender.py 提供统一的导入入口，避免上层脚本直接依赖过多细节模块。

通常无需单独运行本模块，仅作为 mail 包的初始化文件使用。
"""
from .mail import send_emails

__all__ = ["send_emails"]
