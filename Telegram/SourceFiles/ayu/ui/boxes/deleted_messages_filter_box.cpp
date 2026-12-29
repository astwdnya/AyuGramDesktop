// This is the source code of AyuGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#include "ayu/ui/boxes/deleted_messages_filter_box.h"

#include "boxes/peer_list_box.h"
#include "boxes/peer_list_controllers.h"
#include "history/history.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "window/window_session_controller.h"

namespace AyuBoxes {
namespace {

class FilterChatsController final : public ChatsListBoxController {
public:
	FilterChatsController(
		not_null<Main::Session*> session,
		rpl::producer<QString> title)
	: ChatsListBoxController(session)
	, _session(session)
	, _title(std::move(title)) {
	}

	Main::Session &session() const override {
		return *_session;
	}

	void prepareViewHook() override {
		delegate()->peerListSetTitle(std::move(_title));
	}

	std::unique_ptr<Row> createRow(not_null<History*> history) override {
		return history->inChatList()
			? std::make_unique<Row>(history)
			: nullptr;
	}

	void rowClicked(not_null<PeerListRow*> row) override {
		delegate()->peerListSetRowChecked(row, !row->checked());
	}

private:
	not_null<Main::Session*> _session;
	rpl::producer<QString> _title;

};

} // namespace

void ShowDeletedMessagesFilterBox(
		not_null<Window::SessionController*> controller,
		Fn<void(const std::vector<not_null<PeerData*>> &peers)> callback) {
	auto listController = std::make_unique<FilterChatsController>(
		&controller->session(),
		tr::ayu_DeletedMessagesChooseChats());
	const auto initBox = [=](not_null<PeerListBox*> box) {
		box->addButton(tr::lng_settings_save(), [=] {
			const auto peers = box->collectSelectedRows();
			box->closeBox();
			if (!peers.empty()) {
				callback(peers);
			}
		});
		box->addButton(tr::lng_cancel(), [=] { box->closeBox(); });
	};
	controller->show(
		Box<PeerListBox>(std::move(listController), std::move(initBox)));
}

} // namespace AyuBoxes
