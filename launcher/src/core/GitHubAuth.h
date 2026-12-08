#pragma once

#include <QByteArray>
#include <QNetworkRequest>
#include <QString>
#include <QUrl>

// An optional GitHub token, from XSEMU_GITHUB_TOKEN (else GITHUB_TOKEN), lifts GitHub's anonymous API
// limit of 60 requests an hour to 5000. It goes only to https://api.github.com, and never on an
// asset URL (those can redirect to a storage host); no token set means the request is unchanged.
inline void addGitHubAuth(QNetworkRequest& request)
{
    const QUrl url = request.url();
    if (url.scheme() != QLatin1String("https") || url.host() != QLatin1String("api.github.com"))
        return;
    if (url.path().contains(QLatin1String("/assets/")))
        return;
    QByteArray token = qgetenv("XSEMU_GITHUB_TOKEN").trimmed();
    if (token.isEmpty())
        token = qgetenv("GITHUB_TOKEN").trimmed();
    if (token.isEmpty())
        return;
    request.setRawHeader("Authorization", "Bearer " + token);
}
