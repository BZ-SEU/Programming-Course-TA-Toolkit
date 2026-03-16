"""
SMTP 邮件发送封装模块

整体功能：
- 使用 pydantic-settings 读取 SMTP 配置（服务器地址、端口、账号、授权码等）。
- 基于 SMTP_SSL 封装发送邮件的逻辑，负责建立连接、构造 MIME 消息、设置发件人与收件人等。
- 为上层脚本提供简单的 Emailer 类接口：只需传入主题、正文和附件，即可完成发送。

使用方法（示意）：
    from mail.emailer import Emailer, settings

    emailer = Emailer(settings)
    emailer.send_mail(
        to_addrs=[...],
        subject="作业反馈",
        html_body="<p>同学你好...</p>",
        attachments=[...],
    )
"""
from collections.abc import Iterable
from email.header import Header
from email.mime.multipart import MIMEMultipart
from email.mime.text import MIMEText
from email.utils import formataddr
from pathlib import Path
from smtplib import SMTP_SSL
from typing import Any, Self

from pydantic_settings import BaseSettings


class EmailSettings(BaseSettings):
    SMTP_HOST: str = "smtp.qq.com"
    SMTP_PORT: int = 465
    SMTP_USER: str = "@qq.com"
    SMTP_PASSWORD: str = ""  # 授权码
    SENDER: str = SMTP_USER
    SENDER_NAME: str | None = None


settings = EmailSettings()


class EmailSender:
    def __init__(self, smtp: SMTP_SSL) -> None:
        self.message = MIMEMultipart()
        self.message["From"] = formataddr(pair=(settings.SENDER_NAME, settings.SENDER))
        self.smtp = smtp

    def subject(self, title: str) -> Self:
        self.message["Subject"] = Header(title, "utf-8")
        return self

    def content(self, content: str) -> Self:
        self.message.attach(MIMEText(content, "plain", "utf-8"))
        return self

    def html(self, content: str) -> Self:
        self.message.attach(MIMEText(content, "html", "utf-8"))
        return self

    def attach(self, path_: Any, rename: str | None = None) -> Self:
        path = Path(path_)
        att = MIMEText(path.read_bytes(), "base64", "utf-8")  # type: ignore
        att.set_type("application/octet-stream")
        att.add_header("Content-Disposition", "attachment", filename=rename or path.name)
        self.message.attach(att)
        return self

    def attach_many(self, paths: Iterable[Any]) -> None:
        for path in paths:
            self.attach(path)

    def send(self, *receivers: str) -> None:
        self.message["To"] = ",".join(receivers)
        try:
            err = self.smtp.sendmail(settings.SMTP_USER, receivers, self.message.as_string())
            print("邮件发送成功")
            if err:
                print(err)
        except Exception as e:
            print("邮件发送失败")
            print(e)
        return


class Emailer:
    def __init__(self) -> None:
        self.smtp = SMTP_SSL(settings.SMTP_HOST, settings.SMTP_PORT)
        self.smtp.login(settings.SMTP_USER, settings.SMTP_PASSWORD)

    def launch(self) -> EmailSender:
        return EmailSender(self.smtp)

    def close(self) -> None:
        self.smtp.quit()

    def __enter__(self) -> Self:
        return self

    def __exit__(self, exc_type: Any, exc_val: Any, exc_tb: Any) -> None:
        self.close()
