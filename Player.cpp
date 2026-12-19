#include "Player.h"
#include <Novice.h>

Player::Player()
{}

void Player::Initialize()
{
	pos_ = {640.0f,360.0f};
	radius_ = 50;
}

void Player::Update()
{}

void Player::Draw()
{
	Novice::DrawBox(
		static_cast<int>(pos_.x), 
		static_cast<int>(pos_.y),
		radius_,
		radius_,
		0.0f,
		WHITE,
		kFillModeSolid
	);
}

void Player::MoveRight()
{
	this->pos_.x += this->speed_;
}

void Player::MoveLeft()
{
	this->pos_.x -= this->speed_;
}
